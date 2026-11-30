#!/bin/bash

pushd ../../../../.. || exit
mkdir -p benchmark_results/st_gcn
pushd benchmark_results/st_gcn || exit
../../build/libs/models/nct-action-classifiers/benchmarks/nct_action_classifiers_benchmarks --benchmark_out=raw.json

python3 ../../scripts/process_benchmark_results.py raw.json ../../libs/models/nct-action-classifiers/benchmarks/config.json .

