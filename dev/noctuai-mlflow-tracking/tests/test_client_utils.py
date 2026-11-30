import unittest

from mlflow import MlflowClient
from mlflow.utils.file_utils import TempDir

from nct_mlflow_tracking import client_utils


class TestMLFlowClientUtils(unittest.TestCase):
    def test_creates_new_experiment_if_name_not_present(self):
        name = "my_experiment"

        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            self.assertEqual(client.search_experiments(), [])

            client_utils.get_or_create_experiment(client=client, experiment_name=name)

            experiments = client.search_experiments()
            self.assertEqual(len(experiments), 1)
            self.assertEqual(experiments[0].name, name)

    def test_restores_already_existing_experiment(self):
        name = "my_experiment"

        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            self.assertEqual(client.search_experiments(), [])
            first = client_utils.get_or_create_experiment(
                client=client, experiment_name=name
            )

            # Nothing new created:
            second = client_utils.get_or_create_experiment(
                client=client, experiment_name=name
            )

            experiments = client.search_experiments()
            self.assertEqual(len(experiments), 1)
            self.assertEqual(experiments[0].name, name)
            self.assertEqual(first.name, second.name)
            self.assertEqual(first.experiment_id, second.experiment_id)

    def test_creates_two_different_experiments(self):
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            self.assertEqual(client.search_experiments(), [])

            first = client_utils.get_or_create_experiment(
                client=client, experiment_name="first"
            )
            second = client_utils.get_or_create_experiment(
                client=client, experiment_name="second"
            )

            self.assertNotEqual(first.name, second.name)
            self.assertNotEqual(first.experiment_id, second.experiment_id)
            self.assertEqual(len(client.search_experiments()), 2)

    def test_creates_run_if_none_present(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            run = client_utils.get_or_create_non_nested_run(
                client, experiment_name, run_name="my_run"
            )

            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(len(runs), 1)
            self.assertEqual(runs[0].info.run_uuid, run.info.run_uuid)
            self.assertEqual(runs[0].info.run_name, run.info.run_name)

    def test_finds_and_returns_run_if_already_exists(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            first = client_utils.get_or_create_non_nested_run(
                client, experiment_name, run_name="my_run"
            )
            second = client_utils.get_or_create_non_nested_run(
                client, experiment_name, run_name="my_run"
            )

            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(len(runs), 1)
            self.assertEqual(first.info.run_name, second.info.run_name)
            self.assertEqual(first.info.run_uuid, second.info.run_uuid)

    def test_fails_to_create_unique_flat_run_when_already_exists(self):
        experiment_name = "my_experiment"
        name = "my_run"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            first = client_utils.create_unique_flat_run(client, experiment_name, name)

            with self.assertRaises(ValueError):
                client_utils.create_unique_flat_run(client, experiment_name, name)

            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(len(runs), 1)
            self.assertEqual(runs[0].info.run_uuid, first.info.run_uuid)

    def test_creates_two_unique_flat_runs(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            first = client_utils.create_unique_flat_run(
                client, experiment_name, "first"
            )
            second = client_utils.create_unique_flat_run(
                client, experiment_name, "second"
            )
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])

            self.assertEqual(len(runs), 2)
            self.assertNotEqual(first.info.run_uuid, second.info.run_uuid)

    def test_creates_flat_run_when_a_child_exists_with_the_same_name(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            # Create parent and nested child
            client_utils.create_unique_flat_run(client, experiment_name, "parent")
            child = client_utils.create_unique_nested_run(
                client, experiment_name, "child", parent_run_name="parent"
            )

            # Same name as nested child run - we don't care, as child is nested in
            # parent.
            flat_run = client_utils.create_unique_flat_run(
                client,
                experiment_name,
                "child",
            )

            self.assertNotEqual(flat_run.info.run_uuid, child.info.run_uuid)

    def test_fails_to_create_unique_nested_run_with_no_parents(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            with self.assertRaises(ValueError):
                client_utils.create_unique_nested_run(
                    client, experiment_name, "child", parent_run_name="parent"
                )

    def test_creates_unique_nested_run_under_given_parent(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            parent = client_utils.create_unique_flat_run(
                client,
                experiment_name,
                "parent",
            )
            child = client_utils.create_unique_nested_run(
                client, experiment_name, "child", parent_run_name="parent"
            )

            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(len(runs), 2)
            self.assertEqual(child.data.tags["mlflow.parentRunId"], parent.info.run_id)

    def test_fails_to_create_nested_run_when_nested_name_already_exists(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            client_utils.create_unique_flat_run(
                client,
                experiment_name,
                "parent",
            )
            client_utils.create_unique_nested_run(
                client, experiment_name, "child", parent_run_name="parent"
            )

            with self.assertRaises(ValueError):
                # "Child run already exists
                client_utils.create_unique_nested_run(
                    client, experiment_name, "child", parent_run_name="parent"
                )

    def test_creates_nested_run_if_flat_run_exists_with_the_same_name(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            flat = client_utils.create_unique_flat_run(
                client,
                experiment_name,
                "child",
            )
            client_utils.create_unique_flat_run(
                client,
                experiment_name,
                "parent",
            )
            # Can have the same name, as it is nested within parent
            child = client_utils.create_unique_nested_run(
                client, experiment_name, "child", parent_run_name="parent"
            )

            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(len(runs), 3)
            self.assertNotEqual(flat.info.run_uuid, child.info.run_uuid)

    def test_creates_nested_run_if_the_same_nested_name_exists_under_different_parent(
        self,
    ):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            client_utils.create_unique_flat_run(
                client,
                experiment_name,
                "first_parent",
            )
            client_utils.create_unique_nested_run(
                client, experiment_name, "child", parent_run_name="first_parent"
            )
            client_utils.create_unique_flat_run(
                client,
                experiment_name,
                "second_parent",
            )
            client_utils.create_unique_nested_run(
                client, experiment_name, "child", parent_run_name="second_parent"
            )

    def test_picks_up_correct_runs_if_both_exists_on_different_nesting_levels(self):
        experiment_name = "my_experiment"
        with TempDir() as tmp:
            client = MlflowClient(tracking_uri=tmp.path())
            experiment = client_utils.get_or_create_experiment(client, experiment_name)
            runs = client.search_runs(experiment_ids=[experiment.experiment_id])
            self.assertEqual(runs, [])

            flat_run = client_utils.create_unique_flat_run(
                client,
                experiment_name,
                "child",
            )
            _ = client_utils.create_unique_flat_run(
                client,
                experiment_name,
                "parent",
            )
            nested_run = client_utils.create_unique_nested_run(
                client, experiment_name, "child", parent_run_name="parent"
            )

            expected_flat = client_utils.get_or_create_non_nested_run(
                client, experiment_name, "child"
            )
            expected_nested = client_utils.get_or_create_nested_run(
                client, experiment_name, "child", "parent"
            )

            self.assertEqual(expected_nested.info.run_uuid, nested_run.info.run_uuid)
            self.assertEqual(expected_flat.info.run_uuid, flat_run.info.run_uuid)


if __name__ == "__main__":
    unittest.main()
