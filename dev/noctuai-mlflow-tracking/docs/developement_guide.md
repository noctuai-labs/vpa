# Introduction
This document outlines basic steps you might want to go throught when expanding, refreshing
or simply maintaining this repository.

# Basic setup
You want to install dev environment, with linter, tests and all that. Pull the repo,
checkout from master and do:
`pip install .[dev]`

The above will pull all necessary dependencies for code developement.

### Running tests:
Pytest is used. To run all tests: `make test`.

### Running linter:
Pre-commit is used. To lint entire code: `make lint`.  
The above will: attempt to fix existing codebase but will return error if the code is badly formatted.
Please run this command before submitting Pull Request.

# Distributing package
Currently there are two steps to distribute the package:  
1. Bump version in setup.py + tag appropriate commit with this version.  
2. Build pip package (.whl) and upload to internal Nexus repository.  

### 1. Bump version
Go to setup.py and change version to a newer one. After merging bumped version, make sure to
create a new git tag:
`git tag -a v<your-new-version>`
and push it:
`git push origin v<your-new-version>`

For example, to push version v1.3.2 I would run:
`git tag -a v1.3.2` and `git push origin v1.3.2`

### Build and upload pip package.
Some users prefer to install this package via pip from Nexus. It is your responsibility to also upload
the package to Nexus.

To build Python wheels: `make build-wheel`  
The above will create a `.whl` file in `dist/` folder. Next, we need to upload this folder to Nexus.

To upload to Nexus: `make nexus-upload`  
The above will upload package, with the version specified in `setup.py`.

To clean build artifacts (and prevent unwanted upload), run: `make clean`

# CI / CD
On every PR, Bitbucket runs tests, linter and some other checks. To preview or modify
the CI/CD job check out `bitbucket-pipelines.yml`.

Alternatively, Bitbucket docs: https://support.atlassian.com/bitbucket-cloud/docs/get-started-with-bitbucket-pipelines/
