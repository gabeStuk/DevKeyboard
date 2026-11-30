#!/bin/bash
mkdir -p build
rm -rf build/
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_BUILD_TYPE=Debug -G Ninja