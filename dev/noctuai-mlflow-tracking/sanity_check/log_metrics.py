from argparse import ArgumentParser

from nct_mlflow_tracking.mlflow_tracker import MLFlowTracker


def _parse_arguments():
    parser = ArgumentParser()
    parser.add_argument("-n", "--run_name", default="train_p1", type=str)
    parser.add_argument("-b", "--batch_size", default=32, type=int)
    parser.add_argument("-a", "--accuracy", default=0.54, type=float)
    return parser.parse_args()


def main():
    """Imitate a train/eval job."""
    args = _parse_arguments()
    tracker = MLFlowTracker(
        experiment_name="dummy_experiment",
        run_name=args.run_name,
        parent_run_name="my-awesome-pipeline",
    )

    tracker.log_param(name="batch_size", value=args.batch_size)

    tracker.log_metric(name="acc", value=args.accuracy, step=1)
    tracker.log_metric(name="acc", value=args.accuracy + 0.21, step=2)


if __name__ == "__main__":
    main()
