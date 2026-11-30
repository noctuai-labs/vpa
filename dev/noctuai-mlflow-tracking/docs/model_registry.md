# Model Registry
This doc showcases how you can upload new versions / download models from MLFLow model registry.

### Initial assumptions
I assume, that the model you have to register:  
1. is associated with a group of MLFlow runs, that created this checkpoint / model etc.  
2. can be expressed in multiple standards (.onnx, .tflite etc).  
3. should be possible to download by production code, only in the desired format.  

Let's see how can we achieve this with this package:

##### 1. A group of runs.
MLFlow allows us to create 'nested' runs. Here, I am using `MLFlowTracker` to group
train and evaluation steps under a single run, called `pipeline_1`:
```python
from nct_mlflow_tracking import MLFlowTracker

# Assume we create tracker in train.py
tracker = MLFlowTracker(
    tracking_uri="http://localhost:5000",
    experiment_name="my_awesome_experiment",
    parent_run_name="pipeline_1",
    run_name="training_for_30_epochs"
)
# (...) training and all other logic.

# This is a separate script: e.g. evaluate.py
tracker = MLFlowTracker(
    tracking_uri="http://localhost:5000",
    experiment_name="my_awesome_experiment",
    parent_run_name="pipeline_1",
    run_name="evaluate_after_30_epochs"
)
# (...) evaluating + logging.
```
Pretty standard stuff. Let's assume we exported the model to ONNX format, thus having `model.onnx` file.

##### 2. Register group of runs as model
In MLFlow you don't register a single file / directory as Registered Model. Rather you register one of your runs
as new Registered Model. 

Let's see an example:  
- I want to register new `FooModel` version  
- my model file is `model.onnx`  
- it originates from `pipeline_1`  

Thus, I have to:  
1. mark the `pipeline_1` grouped run, as new version of `FooModel`.  
2. create dummy-run under `pipeline_1` to hold exported models artifacts.

I can achieve this via `register_run_as_model` utility:
```python
from nct_mlflow_tracking import register_run_as_model

register_run_as_model(
    tracking_uri="http://localhost:5000",
    experiment_name="my_awesome_experiment",
    parent_run_name="pipeline_1",
    model_name="FooModel",
    model_file_or_directory="model.onnx",
    description="This can be changed later so no worries."
)
```
The above snippet creates dummy run, called `exported-models` under `pipeline_1`, where `model.onnx` will be stored.

All our exported files, whether it is docs, metadata or model files can be grouped as artifacts under this 
`exported-models`.

##### 3. Downloading the model.
We can manually download the model from the WebUI, in the `exported-models` run, under artifacts section.

We can however achieve better result programmatically. The following assumes you are using Azure Blob Storage for 
storing artifacts:
```python
from nct_mlflow_tracking import AzureRegistryClient

registry = AzureRegistryClient("http://localhost:5000")

registry.download(
    name="FooModel",
    filename="model.onnx",
    version="latest",
    dst_path="local_directory/models",
)
```
Few notes on the arguments:  
- `name`: The name of your model in registry.  
- `filename`: The registry can hold multiple filenames, e.g. .tflite or .onnx files. Specify which one you want to download.      
- `version`: string version: 1, 2, 3, 4 or "latest" for latest model (MLFlow forces this versioning schema).  
- `dst_path`: where you want the files to land.

NOTE: if the files exist (and their checksum matches) the download will be skipped.

##### 4. (Optional) Appending new model format.

Sometimes we export + register the model in ONNX, but after some time we also want to have TFLite version.  
Lucky for us, MLFlow runs are mutable, we can simply use the tracker:
```python
from nct_mlflow_tracking import MLFlowTracker

tracker = MLFlowTracker(
    tracking_uri="http://localhost:5000",
    experiment_name="my_awesome_experiment",
    parent_run_name="pipeline_1",
    allow_mutable=True,  # Tell tracker it's ok to mutate run.
    run_name="exported-models",  # Created automatically in step 2.
)
tracker.log_artifact("model.tflite")
```