#!/bin/bash

pushd ../../../../.. || exit
mkdir -p benchmark_results/fall_classifiers
pushd benchmark_results/fall_classifiers || exit
../../build/libs/models/nct-fall-classifiers/benchmarks/nct_fall_classifiers_model_runner_benchmarks --benchmark_out=raw.json

python3 ../../scripts/process_benchmark_results.py raw.json ../../libs/models/nct-fall-classifiers/benchmarks/config.json .

