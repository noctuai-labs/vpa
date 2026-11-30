import unittest

from mlflow import MlflowClient
from mlflow.utils.file_utils import TempDir

from nct_mlflow_tracking.mlflow_tracker import MLFlowTracker


class TestMLFlowTracker(unittest.TestCase):
    def test_tracker_creates_flat_experiment_with_a_single_run(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            MLFlowTracker(
                experiment_name=experiment_name,
                run_name="run_name",
                tracking_uri=tmp.path(),
            )

            client = MlflowClient(tracking_uri=tmp.path())
            experiments = client.search_experiments()
            self.assertEqual(len(experiments), 1)
            runs = client.search_runs(experiment_ids=[experiments[0].experiment_id])
            self.assertEqual(len(runs), 1)
            self.assertNotIn("mlflow.parentRunId", runs[0].data.tags)

    def test_tracker_fails_to_create_unique_flat_run_if_already_exists(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            MLFlowTracker(
                experiment_name=experiment_name,
                run_name="run_name",
                tracking_uri=tmp.path(),
            )
            with self.assertRaises(ValueError):
                MLFlowTracker(
                    experiment_name=experiment_name,
                    run_name="run_name",
                    tracking_uri=tmp.path(),
                )

    def test_tracker_creates_grouped_experiments_with_nested_run(self):
        experiment_name = "my_experiment"
        parent_name = "parent"
        child_name = "child"

        with TempDir() as tmp:
            MLFlowTracker(
                experiment_name=experiment_name,
                run_name=child_name,
                tracking_uri=tmp.path(),
                parent_run_name=parent_name,
            )

            client = MlflowClient(tracking_uri=tmp.path())
            experiments = client.search_experiments()
            runs = client.search_runs(experiment_ids=[experiments[0].experiment_id])
            self.assertEqual(len(runs), 2)
            child, parent = None, None
            for run in runs:
                if "mlflow.parentRunId" in run.data.tags:
                    child = run
                else:
                    parent = run

            self.assertEqual(child.data.tags["mlflow.parentRunId"], parent.info.run_id)

    def test_fails_to_create_nested_run_if_already_exists(self):
        experiment_name = "my_experiment"
        parent_name = "parent"
        child_name = "child"
        with TempDir() as tmp:
            MLFlowTracker(
                experiment_name=experiment_name,
                run_name=child_name,
                tracking_uri=tmp.path(),
                parent_run_name=parent_name,
            )
            with self.assertRaises(ValueError):
                MLFlowTracker(
                    experiment_name=experiment_name,
                    run_name=child_name,
                    tracking_uri=tmp.path(),
                    parent_run_name=parent_name,
                )

    def test_creates_two_unique_runs_nested_under_single_parent(self):
        experiment_name = "my_experiment"
        parent_name = "parent"
        with TempDir() as tmp:
            MLFlowTracker(
                experiment_name=experiment_name,
                run_name="first",
                tracking_uri=tmp.path(),
                parent_run_name=parent_name,
            )
            MLFlowTracker(
                experiment_name=experiment_name,
                run_name="second",
                tracking_uri=tmp.path(),
                parent_run_name=parent_name,
            )

            client = MlflowClient(tracking_uri=tmp.path())
            experiments = client.search_experiments()
            self.assertEqual(len(experiments), 1)
            runs = client.search_runs(experiment_ids=[experiments[0].experiment_id])
            self.assertEqual(len(runs), 3)

    def test_can_append_to_flat_run_with_allow_mutable_option(self):
        experiment_name = "my_experiment"
        child_name = "child"
        with TempDir() as tmp:
            MLFlowTracker(
                experiment_name=experiment_name,
                run_name=child_name,
                tracking_uri=tmp.path(),
            )
            MLFlowTracker(
                experiment_name=experiment_name,
                run_name=child_name,
                tracking_uri=tmp.path(),
                allow_mutable=True,
            )

            client = MlflowClient(tracking_uri=tmp.path())
            experiments = client.search_experiments()
            self.assertEqual(len(experiments), 1)
            runs = client.search_runs(experiment_ids=[experiments[0].experiment_id])
            self.assertEqual(len(runs), 1)

    def test_can_append_to_nested_run_with_allow_mutable_option(self):
        experiment_name = "my_experiment"
        parent_name = "parent"
        child_name = "child"
        with TempDir() as tmp:
            MLFlowTracker(
                experiment_name=experiment_name,
                run_name=child_name,
                tracking_uri=tmp.path(),
                parent_run_name=parent_name,
            )
            MLFlowTracker(
                experiment_name=experiment_name,
                run_name=child_name,
                tracking_uri=tmp.path(),
                parent_run_name=parent_name,
                allow_mutable=True,
            )

            client = MlflowClient(tracking_uri=tmp.path())
            experiments = client.search_experiments()
            self.assertEqual(len(experiments), 1)
            runs = client.search_runs(experiment_ids=[experiments[0].experiment_id])
            self.assertEqual(len(runs), 2)


if __name__ == "__main__":
    unittest.main()
