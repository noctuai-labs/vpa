# Introduction #
This is a utility repository that helps to automatically organize and manage the experiments (and runs) 
using [MLFLow](https://mlflow.org/).

# How to use?

### Installation

Run `pip install .` in this directory.

### Azure artifact storage

Set `MLFLOW_TRACKING_USERNAME`, `MLFLOW_TRACKING_PASSWORD`, and
`AZURE_STORAGE_CONNECTION_STRING` in your environment using credentials
for your own MLflow server and Azure storage account. Set `tracking_uri`
to your MLflow server.

```python
from nct_mlflow_tracking import MLFlowTracker

tracker = MLFlowTracker(
    tracking_uri="http://localhost:5000",
    experiment_name="your_experiment_name",
    run_name="for_example_training_for_30_epochs"
)

tracker.log_metric(name="accurcy", value=0.99, step=1)
tracker.log_artifact("/path/to/local/dir/or/file")
```
Open the MLflow UI to see your experiments and artifacts.

### Launching MLFLow UI
In terminal: `mlflow ui --backend-store-uri <path-to-uri>`

### Logging
A single `MLFlowTracker` instance manages the creation of (and fetching existing) experiments and runs.  
(For how are runs organized read "Limitations" section).


#### Example 1: single run, under a single experiment
```python
import random
from nct_mlflow_tracking import MLFlowTracker

tracker = MLFlowTracker(
    tracking_uri="my_local_directory/",
    experiment_name="my_awesome_experiment",
    run_name="training_for_30_epochs"
)

for epoch in range(10):
    # (...) train the model here
    accuracy = random.uniform(0.0, 1.0)
    tracker.log_metric(name="accuracy", value=accuracy, step=epoch)
```
The above will do the following:  
1. Create `my_local_directory` if it does not exist.  
2. Create `my_awesome_experiment` if it does not exist or connect to existing.  
3. Create a run called `training_for_30_epochs` and log 10 accuracy values to it.  

We can inspect those values by running: `cd my_local_directory` and `mlflow ui` in terminal.

`MLFlowTracker` supports most logging options that are available in [MLflowClient API](https://www.mlflow.org/docs/latest/python_api/mlflow.client.html).

#### Example 2: Grouped Runs
ML experiments rarely consist of a single train job. We often would like to evaluate multiple 
checkpoints, sometimes on multiple datasets. Having all the jobs flattened in a gigantic list is literally worse than
raw Tensorboard. This is where grouped runs come to the rescue.

We can pass `parent_run_name` to `MLFlowTracker` constructor:

```python
from nct_mlflow_tracking import MLFlowTracker

tracker = MLFlowTracker(
    tracking_uri="my_local_directory/",
    experiment_name="my_awesome_experiment",
    parent_run_name="pipeline_1",
    run_name="training_for_30_epochs"
)
```

The above will all the things as `Example 1`, but additionally it will fetch (or create) a run called `pipeline_1` and 
attach `training_for_30_epochs` to that parent.

We can execute this multiple times with different `run_name`, under different python scripts:
```python
from nct_mlflow_tracking import MLFlowTracker

# Assume we create tracker in train.py
tracker = MLFlowTracker(
    tracking_uri="my_local_directory/",
    experiment_name="my_awesome_experiment",
    parent_run_name="pipeline_1",
    run_name="training_for_30_epochs"
)
# (...) training and all other logic.

# This is a separate script: e.g. evaluate.py
tracker = MLFlowTracker(
    tracking_uri="my_local_directory/",
    experiment_name="my_awesome_experiment",
    parent_run_name="pipeline_1",
    run_name="evaluate_after_30_epochs"
)
# (...) evaluating + logging.
```
The above will create two runs: `training_for_30_epochs` + `evaluate_after_30_epochs` and group them under `pipeline_1`.

### Model Registry
We can (and should) also register models in MLFlow. For more info, check out `docs/model_registry.md`

### Limitations
Some limitations are native to MLFLow, some I had to introduce so that automatic management works.

#### 1. Experiment names must be unique.
You cannot have two experiments called "fire-and-smoke" under single database.

#### 2. run_names and group_names must be unique within single experiment.
You cannot create the same run twice, under a single experiment. Running:
```python
MLFlowTracker(
    experiment_name="my_awesome_experiment",
    run_name="training_for_30_epochs"
)
MLFlowTracker(
    experiment_name="my_awesome_experiment",
    run_name="training_for_30_epochs"
)
```
will raise `ValueError`. We do NOT want to destroy the original run by overwriting it's values.

#### 3. run_names must be unique within single group.
Same as Limitation No. 2, but on group level. Running:
```python
MLFlowTracker(
    experiment_name="my_awesome_experiment",
    parent_run_name="fizz",
    run_name="training_for_30_epochs"
)
MLFlowTracker(
    experiment_name="my_awesome_experiment",
    parent_run_name="fizz",
    run_name="training_for_30_epochs"
)
```
will raise `ValueError`. If you want to explicitly change the data under run, pass `allow_mutable=True`:
```python
MLFlowTracker(
    experiment_name="my_awesome_experiment",
    parent_run_name="fizz",
    run_name="training_for_30_epochs",
    allow_mutable=True,
)
```

However, it is possible to create two runs with the same name under different groups. The below: 
```python
MLFlowTracker(
    experiment_name="my_awesome_experiment",
    parent_run_name="fizz",
    run_name="training_for_30_epochs"
)
MLFlowTracker(
    experiment_name="my_awesome_experiment",
    parent_run_name="buzz",
    run_name="training_for_30_epochs"
)
```
will work OK and is encouraged.

# I want to contribute code ###

### Quickstart:
To install dev dependencies and this repo, run `pip install -e .[dev]`    
To run all tests: `make test`    
To run linter: `make lint`  

For more advanced functionality, like uploading pypi package to Nexus, 
check out `docs/developement_guide.md`.

### Things that need adding
##### 1. Pytorch Lightning Callback  
Add `pytorch_lightning` callback in `nct_mlflow_tracking/pytorch_lightning/` that
is similar to Keras callback, under `nct_mlflow_tracking/keras`.  

NOTE: do not add `pytorch_lignitning` as a dependency to this project. We rely strictly on the users to install those themselves
if they want to use it.

## License

Project code is available under [AGPL-3.0-only](../../LICENSE). A separate Enterprise license is available for proprietary use of our code.
