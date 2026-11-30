import atexit
import os.path
from typing import Any, Optional

import mlflow
from mlflow.entities.model_registry import ModelVersion

from nct_mlflow_tracking import client_utils
from nct_mlflow_tracking._nct_mlflow_logger import LOGGER


class MLFlowTracker:
    """Convenience wrapper around mlflow.client.MlflowClient and MLFlow's Tracking API.

    Args:
        experiment_name: str. Name of the experiment to create, or fetch existing.
            Runs or groups of runs, will be created under this name.
        run_name: str. Metrics and artifacts will be logged to this run. Note that
            run names must be unique, either within group or within experiment (they
            do NOT have to be unique within two separate groups).
        tracking_uri: str (optional). Will try to connect MLFlow client to this URI. If
            not provided, will create and use the default one (mlruns directory on your
            local filesystem).
        parent_run_name: str (optional). AKA group name. If provided, will attach
            `run_name` to a group called `parent_run_name`. If `parent_run_name` does
            NOT exist, it will be created.

    Raises:
        ValueError:
            If run_name already exists on experiment OR group level.

    Example usage:
    We can create the tracker and log various metrics. Experiment and run creation are
    managed, behind the scenes for you:
    ```python
    tracker = MLFlowTracker(
        tracking_uri="...",
        experiment_name="fire-smoke",
        run_name="efficientnet_0.8_unfreeze",
    )

    for e in epochs:
        # (...) train the model here
        tracker.log_metric(name="accuracy", value=acc, step=epoch)
    ```

    You can use a majority of MLFlow's Client logging functions:
    https://www.mlflow.org/docs/latest/python_api/mlflow.client.html
    """

    def __init__(
        self,
        experiment_name: str,
        run_name: str,
        tracking_uri: Optional[str] = None,
        parent_run_name: Optional[str] = None,
        allow_mutable: bool = False,
    ):
        # By default, mlruns/ directory is used:
        self._tracking_uri = tracking_uri if tracking_uri is not None else "mlruns"

        self._client = mlflow.client.MlflowClient(tracking_uri=tracking_uri)
        self._experiment = client_utils.get_or_create_experiment(
            client=self._client, experiment_name=experiment_name
        )

        if parent_run_name:
            self._parent_run = client_utils.get_or_create_non_nested_run(
                client=self._client,
                experiment_name=experiment_name,
                run_name=parent_run_name,
            )

            if allow_mutable:
                self._run = client_utils.get_or_create_nested_run(
                    client=self._client,
                    experiment_name=experiment_name,
                    run_name=run_name,
                    parent_run_name=parent_run_name,
                )

            else:
                self._run = client_utils.create_unique_nested_run(
                    client=self._client,
                    experiment_name=experiment_name,
                    run_name=run_name,
                    parent_run_name=parent_run_name,
                )

        else:
            self._parent_run = None
            if allow_mutable:
                self._run = client_utils.get_or_create_non_nested_run(
                    client=self._client,
                    experiment_name=experiment_name,
                    run_name=run_name,
                )

            else:
                self._run = client_utils.create_unique_flat_run(
                    client=self._client,
                    experiment_name=experiment_name,
                    run_name=run_name,
                )

        # Mark runs as finished upon this class destruction
        atexit.register(self._destructor)

    def _destructor(self):
        # If we somehow deleted tracking_uri while Tracker still exists
        # MLFlow will explode.
        if os.path.exists(self._tracking_uri):
            self._client.set_terminated(self._run.info.run_id)
            if self._parent_run:
                self._client.set_terminated(self._parent_run.info.run_id)

    def log_metric(self, name: str, value: float, step: Optional[int] = None):
        """Wrap for mlflow.log_metric()."""
        self._client.log_metric(
            run_id=self._run.info.run_id, key=name, value=value, step=step
        )

    def log_artifact(self, local_path: str, artifact_path: Optional[str] = None):
        """Wrap for mlflow.log_artifact()."""
        # TODO: should this be log artifacts?
        self._client.log_artifact(
            run_id=self._run.info.run_id,
            local_path=local_path,
            artifact_path=artifact_path,
        )

    def log_param(self, name: str, value: Any):
        """Wrapp for mlflow.log_param()."""
        self._client.log_param(run_id=self._run.info.run_id, key=name, value=value)

    def log_dict(self, dictionary: Any, artifact_file: str):
        """Wrap for mlflow.log_dict()."""
        self._client.log_dict(
            run_id=self._run.info.run_id,
            dictionary=dictionary,
            artifact_file=artifact_file,
        )

    def log_figure(self, figure: Any, artifact_file: str):
        """Wrap for mlflow.log_figure()."""
        self._client.log_figure(
            run_id=self._run.info.run_id, figure=figure, artifact_file=artifact_file
        )

    def log_image(self, image: Any, artifact_file):
        """Wrap for mlflow.log_image()."""
        self._client.log_image(
            run_id=self._run.info.run_id, image=image, artifact_file=artifact_file
        )

    def log_text(self, text: str, artifact_file: str):
        """Wrap for mlflow.log_text()."""
        self._client.log_text(
            run_id=self._run.info.run_id, text=text, artifact_file=artifact_file
        )

    @property
    def run_id(self) -> str:
        """Return ID of the run which log to."""
        return self._run.info.run_id

    @property
    def run_name(self) -> str:
        """Return name of the run which log to."""
        return self._run.info.run_name

    @property
    def experiment_name(self) -> str:
        """Return name of the currently active experiment."""
        return self._experiment.name

    @property
    def parent_run_name(self) -> Optional[str]:
        """Return name of parent run, if present."""
        if self._parent_run:
            return self._parent_run.info.run_name

    @property
    def parent_run_id(self) -> Optional[str]:
        """Return ID of parent run, if present."""
        if self._parent_run:
            return self._parent_run.info.run_id

    @property
    def tracking_uri(self) -> str:
        """Return currently set tracking_uri for MLFlow."""
        return self._tracking_uri

    def mark_parent_run_as_model_version(
        self, model_name: str, description: Optional[str] = None
    ) -> ModelVersion:
        """Mark parent_run as new ModelVersion, visible in MLFLow's Model Registry."""
        if self._parent_run is None:
            raise ValueError("Currently only parent runs can be registered.")

        uri = self._tracking_uri
        if not uri.endswith("/"):
            uri += "/"

        source = (
            f"{uri}#/experiments/"
            f"{self._experiment.experiment_id}"
            f"/runs/"
            f"{self._parent_run.info.run_uuid}"
        )

        model_names = [x.name for x in self._client.search_registered_models()]
        if model_name not in model_names:
            LOGGER.info(f"Creating new registered model: {model_name}")
            self._client.create_registered_model(name=model_name)

        return self._client.create_model_version(
            name=model_name,
            source=self._parent_run.info.artifact_uri,
            run_id=self._parent_run.info.run_id,
            run_link=source,
            description=description,
        )
