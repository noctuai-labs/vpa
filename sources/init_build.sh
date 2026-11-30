#!/bin/bash

rm -rf build/
mkdir -p build

pushd build
cmake -DCMAKE_BUILD_TYPE=RelWithDebugInfo -DDOWNLOAD_MODELS=OFF -DENCRYPT_MODELS=OFF ..
popd
