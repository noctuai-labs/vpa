#!/bin/bash

rm -rf /opt/noctuai/*

pushd build
make -j${MAKE_THREADS} install