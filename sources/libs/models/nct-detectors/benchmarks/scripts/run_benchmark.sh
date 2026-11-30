#!/bin/bash

pushd ../../../../.. || exit
mkdir -p benchmark_results/detector
pushd benchmark_results/detector || exit
../../build/libs/models/nct-detectors/benchmarks/nct_detector_benchmarks --benchmark_out=raw.json

python3 ../../scripts/process_benchmark_results.py raw.json ../../libs/models/nct-detectors/benchmarks/config.json .

