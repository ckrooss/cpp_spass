#!/usr/bin/env bash
set -euo pipefail

cmake --fresh --preset linux
cmake --build --preset linux
ctest --test-dir build/linux --output-on-failure --no-tests=error

cd build/linux
tar -czf ../../linux.tar.gz -T binaries.txt fork-exec/child \
    modules/*.so ld_preload/*.so* lohmann_unicode/testfile
