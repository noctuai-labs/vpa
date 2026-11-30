import os
import shutil
import signal
import sqlite3
import subprocess
import unittest

from mlflow.client import MlflowClient

from nct_mlflow_tracking import register_run_as_model


class TestMLFlowTracker(unittest.TestCase):
    _DATABASE_NAME = "dummy_db"
    _ARTIFACT_ROOT = "artifacts/"
    TRACKING_URI = "http://localhost:5000"

    process = None

    def setUp(self) -> None:
        sqlite3.connect(self._DATABASE_NAME)

        cmd = (
            f"mlflow server "
            f"--backend-store-uri sqlite:///{self._DATABASE_NAME} "
            f"--default-artifact-root {self._ARTIFACT_ROOT} "
            f"--host 0.0.0.0 --port 5000"
        )

        self.process = subprocess.Popen(
            cmd, stdout=subprocess.PIPE, shell=True, preexec_fn=os.setsid
        )

    def tearDown(self) -> None:
        # Kill MLFlow server
        os.killpg(os.getpgid(self.process.pid), signal.SIGTERM)

        # Clean up database + artifacts
        os.remove(self._DATABASE_NAME)
        if os.path.exists(self._ARTIFACT_ROOT):
            shutil.rmtree(self._ARTIFACT_ROOT)

    def test_can_create_new_model_version(self):
        # TODO: figure out the dependencies for this test.
        skip_reason = """
        Currently this test relies on full mlflow installation. Ideally, we would like
        to only rely on mlflow-skinny, not to blow up the dependencies (too many deps =
        installation conflicts).

        If it is found, how to do it in a smart way, this skipTest can be removed and
        the test should pass.
        """
        self.skipTest(skip_reason)

        experiment_name = "my_experiment"
        model_name = "FooModel"
        parent_run_name = "run_group"

        client = MlflowClient(tracking_uri=self.TRACKING_URI)
        client.create_registered_model(name=model_name)
        filter_string = "name='{}'".format(model_name)
        versions = client.search_model_versions(filter_string)
        self.assertListEqual(versions, [])

        register_run_as_model(
            tracking_uri=self.TRACKING_URI,
            model_name=model_name,
            experiment_name=experiment_name,
            parent_run_name=parent_run_name,
        )

        versions = client.search_model_versions(filter_string)
        self.assertNotEqual(versions, [])
