#!/bin/bash
CMAKE_INSTALL_PREFIX=/usr
if [ ! -d "build" ]; then
    mkdir -p build
fi
if [ ! -f "build/devkeyboard.so" ]; then
    echo "No local build found, copying over prebuilt file."
    cp release/devkeyboard.so build
fi
cmake --install build