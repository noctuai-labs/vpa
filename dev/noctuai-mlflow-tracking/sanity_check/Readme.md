# Introduction
This is a manual sanity check if things are looking the way we would like them too.

NOTE: This only tests if two nested runs, under single group look OK in the UI.

NOTE 2: You need to manually install `mlflow` to check this as the repository exclusively relies on `mlflow-skinny`
(no webserver, only logging).

A single call to `python log_metric.py` simulates recording metrics from train or eval
jobs, that are executed under a single pipeline run.

AKA, something like:
`python train.py && python evaluate.py` is mimicked by running `python log_metric.py` twice.

We visually make sure in the UI that the runs are correctly recorded.

To run: `bash run.sh`
To exit: CTRL+C.

## License

Project code is available under [AGPL-3.0-only](../../../LICENSE). A separate Enterprise license is available for proprietary use of our code.
