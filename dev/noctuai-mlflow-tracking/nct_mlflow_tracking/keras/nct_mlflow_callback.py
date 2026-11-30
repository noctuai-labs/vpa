import tensorflow as tf
from absl import logging

from nct_mlflow_tracking.mlflow_tracker import MLFlowTracker


class NCTMLFlowCallback(tf.keras.callbacks.Callback):
    """Custom MLFlow callback for logging all metrics per epoch."""

    def __init__(self, tracker: MLFlowTracker, verbose: bool = True):
        super().__init__()
        self._tracker = tracker
        self._verbose = verbose

        if self._verbose:
            logging.info("Logging to MLFlow.")
            logging.info(f"MLFlow's URI: {self._tracker.tracking_uri}")
            logging.info(f"MLFlow's experiment: {self._tracker.experiment_name}")
            if self._tracker.parent_run_name:
                logging.info(
                    f"MLFlow's run group: {self._tracker.parent_run_name}, id: "
                    f"{self._tracker.parent_run_id}"
                )
            logging.info(
                f"MLFlow's run: {self._tracker.run_name}, id: {self._tracker.run_id}"
            )

    def on_epoch_end(self, epoch, logs=None):
        """Log all metrics in epoch end."""
        for name, value in logs.items():
            self._tracker.log_metric(name=name, value=value, step=epoch)
