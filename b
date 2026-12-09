#!/usr/bin/env bash

set -e

rm -rf build
mkdir -p build
pushd build
cmake ../Sources -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
popd

cp ./build/cpu ./Sources/com.tedchamb.cpu.sdPlugin/cpu

rm ./bin/com.tedchamb.cpu.streamDeckPlugin
./DistributionTool -b -i ./Sources/com.tedchamb.cpu.sdPlugin -o bin
