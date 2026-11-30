#!/bin/bash

pushd ../../../../.. || exit
mkdir -p benchmark_results/trt_pose
pushd benchmark_results/trt_pose || exit
../../build/libs/models/nct-pose-estimators/benchmarks/nct_pose_estimators_benchmarks --benchmark_out=raw.json

python3 ../../scripts/process_benchmark_results.py raw.json ../../libs/models/nct-pose-estimators/benchmarks/config.json .