#!/bin/bash

rm -rf /opt/noctuai/*
rm -rf build/
mkdir -p build

pushd build
cmake -DCMAKE_BUILD_TYPE=Release .. && \
make -j${MAKE_THREADS} install