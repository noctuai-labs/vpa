from setuptools import setup

# Optional dependencies
_LINTER_REQUIRES = ["pre-commit~=3.0.2"]
_TEST_REQUIRES = ["pytest~=7.1.3"]
_DEV_REQUIRES = ["twine"] + _LINTER_REQUIRES + _TEST_REQUIRES

setup(
    name="noctuai-mlflow-tracking",
    license="AGPL-3.0-only",
    version="1.3.2",
    # We specify .keras and .pytorch_lightning as separate packages
    # so that they are optional, and repo does NOT rely on both TF and Torch
    # (you don't import Tensorflow when importing nct_mlflow_tracking).
    packages=[
        "nct_mlflow_tracking",
        "nct_mlflow_tracking.keras",
        "nct_mlflow_tracking.mlflow_registry_clients",
        "nct_mlflow_tracking.pytorch_lightning",
    ],
    # 1.28.0 is the first version exposing MlflowClient API
    # which we strongly rely upon.
    # Also: we use mlflow-skinny as we only need to client for logging (no need for
    # webserver, pandas and all that stuff).
    install_requires=["mlflow-skinny>=1.28.0,<2.2", "azure-storage-blob", "tqdm"],
    extras_require={
        "lint": _LINTER_REQUIRES,
        "test": _TEST_REQUIRES,
        "dev": _DEV_REQUIRES,
    },
    python_requires=">=3.7",
    description="Utility for tracking experiments using MLFlow.",
)
