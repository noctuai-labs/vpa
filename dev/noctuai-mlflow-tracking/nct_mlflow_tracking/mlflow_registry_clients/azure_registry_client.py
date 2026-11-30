import hashlib
import os
from typing import Optional, Set

from azure.storage.blob import BlobServiceClient
from mlflow.client import MlflowClient
from mlflow.entities import Run
from mlflow.entities.model_registry import ModelVersion
from mlflow.store.entities import PagedList
from tqdm import tqdm

from nct_mlflow_tracking._nct_mlflow_logger import LOGGER


class AzureRegistryClient:
    """Download MLFlow registered models from Azure Blob Storage.

    Expects that 'MLFLOW_TRACKING_USERNAME', 'MLFLOW_TRACKING_PASSWORD' and
    'AZURE_STORAGE_CONNECTION_STRING', environmental variables are set.

    Args:
        tracking_uri: str, path to tracking uri. E.g. 'https://mlflow.noctuai.com/'.
            Cannot be `mlruns/` as we presume Model Registry is used which is only
            supported for more advanced backend stores (like SQLite).
        container_name: str. Name of an Azure container that holds the registered models
            and artifacts. Defaults to 'data'.

    Example usage:
        1. Listing artifacts with a suffix.
        Before downloading we would like to preview what artifacts we can download.
        Assume we'd like to download onnx model for Fire and Smoke, latest version:
        ```python
        c = AzureRegistryClient(tracking_uri="https://mlflow.noctuai.com/")
        c.list_artifacts(name="FireAndSmokeTF", endswith="onnx")
        ```
        will print something like:
        ```
        models/efficient_net_v2_bst_loss/p2/exports/onnx/last/fire-smoke-classifier.onnx
        ```
        2. Downloading desired artifact.
        Different applications can (and should!) be interested only in artifacts they
        care about. There is no need for Android app to download onnx artifacts if it
        only works with .tflite format.

        We can achieve this by running the client before any build steps. Assume we want
        to download the onnx file, listed in the previous step:
        ```python
        c = AzureRegistryClient(tracking_uri="https://mlflow.noctuai.com/")
        c.download(
            name='FireAndSmokeTF',
            filename='models/efficient_net_v2_bst_loss/p2/exports/onnx/last/fire-smoke-classifier.onnx',
            dst_path='where_i_want_this_saved/',
        )
        ```
        NOTE: If the file with the same checksum exists under `dst_path`
        (in this case: `where_i_want_this_saved/fire-smoke-classifier.onnx`) the
        download function will skip download with the message:
        ```
        Found existing file where_i_want_this_saved/fire-smoke-classifier.onnx with the
        same checksum. Skipping download...
        ```
    """

    # Currently hardcoded - change this if proves to be a problem.
    _REGISTERED_MODELS_CHILD_RUN_NAME = "exported-models"

    def __init__(
        self,
        tracking_uri: str,
        container_name: str = "data",
    ):
        self._assert_env_variables_set()

        self._mlflow_client = MlflowClient(tracking_uri=tracking_uri)
        self._azure_container_client = BlobServiceClient.from_connection_string(
            os.getenv("AZURE_STORAGE_CONNECTION_STRING")
        ).get_container_client(container=container_name)

    @staticmethod
    def _assert_env_variables_set():
        required_variables = [
            "MLFLOW_TRACKING_USERNAME",
            "MLFLOW_TRACKING_PASSWORD",
            "AZURE_STORAGE_CONNECTION_STRING",
        ]
        for var in required_variables:
            if not os.getenv(var):
                raise ValueError(f"Could not find `{var}` in environmental variables.")

    # TODO: filter by pattern (extension etc).
    def list_artifacts(
        self, name: str, version: str = "latest", endswith: Optional[str] = None
    ):
        """Print what files can be downloaded for this name/version."""
        model_version = self._find_model_version(name, version)
        parent_run = self._mlflow_client.get_run(model_version.run_id)
        run_to_download = self._get_child_run(
            parent_run=parent_run, child_name=self._REGISTERED_MODELS_CHILD_RUN_NAME
        )
        LOGGER.info(
            f"Found {self._REGISTERED_MODELS_CHILD_RUN_NAME} run. "
            f"Fetching available artifacts... ."
        )
        artifacts = self._get_all_artifact_paths(run_to_download.info.artifact_uri)
        LOGGER.info("Available artifacts: ")
        # TODO: nicer
        for name in artifacts:
            if endswith:  # Filter by suffix
                if name.endswith(endswith):
                    print(name)
            else:
                print(name)

    def _find_model_version(self, name: str, version: str) -> ModelVersion:
        if version == "latest":
            return self._get_max_version(name)

        return self._get_model_version(name, version)

    def _get_max_version(self, name: str) -> ModelVersion:
        model_versions = self._list_model_versions(name)
        return max(model_versions, key=lambda item: int(item.version))

    def _get_model_version(self, name: str, version: str) -> ModelVersion:
        all_model_versions = self._list_model_versions(name)
        for model_version in all_model_versions:
            if model_version.version == version:
                return model_version

        raise ValueError(
            f"Couldn't find the model with provided name ({name}) "
            f"and version ({version}). "
            f"Available versions are: {[m.version for m in all_model_versions]}"
        )

    def _list_model_versions(self, name) -> PagedList[ModelVersion]:
        filter_string = f"name='{name}'"
        model_versions = self._mlflow_client.search_model_versions(filter_string)
        if not model_versions:
            raise ValueError(f"Model: {name} does not seem to have any versions.")

        return model_versions

    def _get_child_run(self, parent_run: Run, child_name: str) -> Run:
        experiment_id = parent_run.info.experiment_id
        for run in self._mlflow_client.search_runs(experiment_ids=[experiment_id]):
            if self._is_child_of_parent(child_run=run, parent_run=parent_run):
                if run.info.run_name == child_name:
                    return run

        raise ValueError(
            f"Could not find {child_name} under {parent_run.info.run_name}"
        )

    def _is_child_of_parent(self, child_run: Run, parent_run: Run):
        current_parent_id = child_run.data.tags.get("mlflow.parentRunId")
        if current_parent_id is None:
            return False  # Not a child at all

        current_parent = self._mlflow_client.get_run(current_parent_id)
        return current_parent.info.run_uuid == parent_run.info.run_uuid

    def _get_all_artifact_paths(self, artifact_uri: str) -> Set[str]:
        results = set()  # Assume all filepaths within bucket must be unique
        # TODO: we already do this, make accept blob_path
        # Strip MLFlow prefixes:
        blob_path = "/".join(artifact_uri.split("/")[-4:])
        blobs = self._azure_container_client.list_blobs(blob_path)
        for b in blobs:
            results.add("/".join(b.name.split("/")[4:]))

        return results

    def download(
        self, name: str, filename: str, version: str = "latest", dst_path: str = "./"
    ):
        """Download registered file from MLFLow Registry."""
        model_version = self._find_model_version(name, version)
        parent_run = self._mlflow_client.get_run(model_version.run_id)
        run_to_download = self._get_child_run(
            parent_run=parent_run, child_name=self._REGISTERED_MODELS_CHILD_RUN_NAME
        )
        LOGGER.info(
            f"Found {self._REGISTERED_MODELS_CHILD_RUN_NAME} run. "
            f"Fetching available artifacts... ."
        )
        artifacts = self._get_all_artifact_paths(run_to_download.info.artifact_uri)

        if filename not in artifacts:
            raise ValueError(
                f"Could not find {filename} in available artifacts for this model name "
                f"and version. Please run `.list_artifacts()` to see what files can be "
                f"downloaded."
            )

        destination_filename = os.path.join(dst_path, filename.split("/")[-1])
        # Strip MLFLow prefixes:
        blob_path = "/".join(run_to_download.info.artifact_uri.split("/")[-4:])
        azure_blob_path = os.path.join(blob_path, filename)

        if os.path.exists(destination_filename):
            current_checksum = md5sum(destination_filename)
            blob_checksum = self._get_blob_checksum(azure_blob_path)

            if current_checksum == blob_checksum:
                LOGGER.info(
                    f"Found existing file {destination_filename} with the same "
                    f"checksum. Skipping download..."
                )
                return

        self._download_blob(azure_blob_path, destination_filename)

    def _get_blob_checksum(self, azure_blob_path: str) -> Optional[str]:
        blob_client = self._azure_container_client.get_blob_client(azure_blob_path)
        artifact_properties = blob_client.get_blob_properties()
        if artifact_properties.content_settings["content_md5"]:
            return artifact_properties.content_settings["content_md5"].hex()
        return None

    def _download_blob(self, azure_blob_path: str, destination_filename: str):
        blob_client = self._azure_container_client.get_blob_client(azure_blob_path)
        artifact_properties = blob_client.get_blob_properties()
        total_length = artifact_properties["size"]

        with open(file=destination_filename, mode="wb") as download_file:
            with tqdm.wrapattr(
                download_file, "write", total=total_length, desc=""
            ) as raw:
                raw.write(
                    self._azure_container_client.download_blob(
                        azure_blob_path
                    ).readall()
                )


def md5sum(filepath: str) -> str:
    """Calculate md5sum of provided file content."""
    with open(filepath, "rb") as f:
        result = hashlib.md5(f.read()).hexdigest()

    return result


if __name__ == "__main__":
    c = AzureRegistryClient(
        tracking_uri="https://mlflow.noctuai.com/",
    )
    c.list_artifacts(name="FireAndSmokeTF", endswith="tflite")

    # c.download(
    #     name="FireAndSmokeTF",
    #     filename="models/efficient_net_v2_bst_loss/p2/exports/onnx/last/fire-smoke-classifier.onnx",
    #     dst_path="foo"
    # )
