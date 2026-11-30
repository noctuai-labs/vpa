from typing import Optional

from nct_mlflow_tracking._nct_mlflow_logger import LOGGER
from nct_mlflow_tracking.mlflow_tracker import MLFlowTracker


def register_run_as_model(
    experiment_name: str,
    parent_run_name: str,
    model_name: str,
    tracking_uri: Optional[str] = None,
    model_file_or_directory: Optional[str] = None,
    description: Optional[str] = None,
):
    """Create a new version of RegisteredModel, based on a group of runs.

    The convention is as follows:

    1. You have a grouped run with multiple sub-runs, each with their own artifacts,
    metrics, etc.

    2. You want to register this grouped run as new exported model, meaning if we
    ever want to inspect the model in prod - we will eventually land in this grouped
    run (which will tell us metrics, parameters etc).

    3. We attach dummy sub-run called `exported-models` to your grouped run where we
    keep all exported models artifacts: .tflite, .onnx models, documentation or further
    directories.

    4. Clients (production / app code) can download which artifact they want, from this
    `exported-models` sub-run, by only providing model_name, version and filename.
    """
    tracker = MLFlowTracker(
        run_name="exported-models",
        experiment_name=experiment_name,
        tracking_uri=tracking_uri,
        parent_run_name=parent_run_name,
    )

    # This can be incrementally done later:
    if model_file_or_directory:
        LOGGER.info("Registering files with exported model...")
        tracker.log_artifact(local_path=model_file_or_directory)

    model_version = tracker.mark_parent_run_as_model_version(
        model_name=model_name, description=description
    )
    LOGGER.info(
        f"Registered run: {parent_run_name} as new version: {model_version.version} "
        f"of {model_name}"
    )
