#! /usr/bin/python3

import argparse
from nct_mlflow_tracking import AzureRegistryClient

parser = argparse.ArgumentParser(prog="MLFlow model downloader")
parser.add_argument("model", type=str, help="The name of model in registry")
parser.add_argument("filename", type=str, help="Single filename under registry")
parser.add_argument("version", type=str, help="Specific version, Please, don't use 'latest'")
parser.add_argument("dst_path", type=str, help="Destination directory")

if __name__ == "__main__":
    args = parser.parse_args()
    registry = AzureRegistryClient("https://mlflow.noctuai.com/")

    print(f"Downloading model {args.model}, {args.filename}, version: {args.version}")

    registry.download(
        name=args.model,
        filename=args.filename,
        version=args.version,
        dst_path=args.dst_path,
    )
