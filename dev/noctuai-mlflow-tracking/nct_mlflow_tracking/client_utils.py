"""Utilities for using mlflow MlflowClient API."""
from typing import Optional, Set

from mlflow import MlflowClient
from mlflow.entities import Experiment, Run
from mlflow.utils.mlflow_tags import MLFLOW_PARENT_RUN_ID

from nct_mlflow_tracking._nct_mlflow_logger import LOGGER


def get_or_create_experiment(client: MlflowClient, experiment_name: str) -> Experiment:
    """Return experiment by provided name, or create a new one."""
    experiment = client.get_experiment_by_name(name=experiment_name)

    if not experiment:
        client.create_experiment(name=experiment_name)
        LOGGER.info(f"Created new experiment: '{experiment_name}'")
    else:
        LOGGER.info(f"Resuming already existing experiment: '{experiment_name}'")

    return client.get_experiment_by_name(name=experiment_name)


def create_unique_flat_run(
    client: MlflowClient,
    experiment_name: str,
    run_name: str,
) -> Run:
    """Create a run if the name is unique, raises error otherwise.

    NOTE: This solution ignores run_names that are part of a group (nested runs).
    """
    experiment = _get_existing_experiment(client, experiment_name)
    other_non_children = _list_non_children(client, experiment_name)

    if run_name in other_non_children:
        raise ValueError(
            "Non-grouped run names must be unique within group names and other "
            f"non-grouped (flat) runs, within the same experiment. Run name: "
            f"'{run_name}' already exists (either as a run, or a group) under "
            f"experiment: '{experiment_name}'"
        )

    new_run = client.create_run(
        experiment_id=experiment.experiment_id, run_name=run_name
    )
    LOGGER.info(
        f"Created unique flat run: '{new_run.info.run_name}', "
        f"id: {new_run.info.run_id}"
    )
    return new_run


def create_unique_nested_run(
    client: MlflowClient,
    experiment_name: str,
    run_name: str,
    parent_run_name: str,
) -> Run:
    """Return a run that is unique within a group (under parent name)."""
    experiment = _get_existing_experiment(client, experiment_name)
    children = _list_children_within_group(client, experiment_name, parent_run_name)

    parent_run = _find_non_nested_run_by_name(
        client, experiment.experiment_id, parent_run_name
    )
    if parent_run is None:
        raise ValueError(
            f"Cannot create nested run, as parent '{parent_run_name}' "
            f"does not exist within experiment: '{experiment_name}'."
        )

    for run in children:
        if run_name == run.info.run_name:
            raise ValueError(
                f"Nested run names must be unique within group. Run name: '{run_name}' "
                f"already exists in group: '{parent_run_name}'. Please, pick a "
                f"different name for this run, or a different group."
            )

    tags = {MLFLOW_PARENT_RUN_ID: parent_run.info.run_id}
    run = client.create_run(
        experiment_id=experiment.experiment_id, run_name=run_name, tags=tags
    )
    LOGGER.info(
        f"Created nested run: '{run.info.run_name}', id: {run.info.run_id}, under "
        f"parent: '{parent_run_name}'."
    )
    return run


def _list_non_children(client: MlflowClient, experiment_name: str) -> Set[str]:
    experiment = _get_existing_experiment(client, experiment_name)
    results = set()
    for run in client.search_runs(experiment_ids=[experiment.experiment_id]):
        if "mlflow.parentRunId" not in run.data.tags:
            results.add(run.info.run_name)
    return results


def _list_children_within_group(
    client: MlflowClient, experiment_name: str, parent_run_name: str
) -> Set[Run]:
    """List children runs within single group (parent_run_name)."""
    experiment = _get_existing_experiment(client, experiment_name)
    results = set()

    for run in client.search_runs(experiment_ids=[experiment.experiment_id]):
        parent_id = run.data.tags.get("mlflow.parentRunId")
        if parent_id and client.get_run(parent_id).info.run_name == parent_run_name:
            results.add(run)
    return results


def _get_existing_experiment(client: MlflowClient, experiment_name: str) -> Experiment:
    experiment = client.get_experiment_by_name(name=experiment_name)
    if not experiment:
        raise ValueError(
            f"Cannot list parent runs with nonexistent experiment: {experiment_name}"
        )
    return experiment


def get_or_create_non_nested_run(
    client: MlflowClient, experiment_name: str, run_name: str
) -> Run:
    """Return an existing, non-nested run, or create a new one."""
    experiment = client.get_experiment_by_name(experiment_name)
    existing_run = _find_non_nested_run_by_name(
        client=client, experiment_id=experiment.experiment_id, run_name=run_name
    )
    if existing_run:
        LOGGER.info(
            f"Returning already existing run: '{existing_run.info.run_name}', "
            f"{existing_run.info.run_id}"
        )
        return existing_run

    run = client.create_run(experiment_id=experiment.experiment_id, run_name=run_name)
    LOGGER.info(f"Created run: '{run.info.run_name}', id: {run.info.run_id}")
    return run


def _find_non_nested_run_by_name(
    client: MlflowClient, experiment_id: str, run_name: str
) -> Optional[Run]:
    for run in client.search_runs(experiment_ids=[experiment_id]):
        if MLFLOW_PARENT_RUN_ID not in run.data.tags and run.info.run_name == run_name:
            return run
    return None


def get_or_create_nested_run(
    client: MlflowClient,
    experiment_name: str,
    run_name: str,
    parent_run_name: str,
) -> Run:
    """Return existing nested run, or create a new one."""
    experiment = _get_existing_experiment(client, experiment_name)
    children = _list_children_within_group(client, experiment_name, parent_run_name)
    for child in children:
        if run_name == child.info.run_name:
            LOGGER.info(
                f"Returning already existing nested run '{run_name}', "
                f"{child.info.run_uuid}"
            )
            return child

    # Create new nested run if it doesn't exist
    parent_run = _find_non_nested_run_by_name(
        client, experiment.experiment_id, parent_run_name
    )
    if parent_run is None:
        raise ValueError(
            f"Cannot create nested run, as parent '{parent_run_name}' "
            f"does not exist within experiment: '{experiment_name}'."
        )
    tags = {MLFLOW_PARENT_RUN_ID: parent_run.info.run_id}
    run = client.create_run(
        experiment_id=experiment.experiment_id, run_name=run_name, tags=tags
    )
    LOGGER.info(
        f"Created nested run: '{run.info.run_name}', id: {run.info.run_id}, under "
        f"parent: '{parent_run_name}'."
    )
    return run
