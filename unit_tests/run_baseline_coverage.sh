#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"

BUILD=../build-baseline
DIR="$BUILD/CMakeFiles/AlgoVisionTests.dir/Source"
SRC='*/AlgoVision/AlgoVision/Source/*'

rm -rf "$BUILD" baseline-coverage
cmake -S ../AlgoVision/AlgoVision -B "$BUILD" -G Ninja -DBUILD_TESTS_ONLY=ON \
      -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="--coverage"
cmake --build "$BUILD" --target AlgoVisionTests

lcov -z -d "$DIR"
lcov --rc branch_coverage=1 -c -i -d "$DIR" --include "$SRC" -o "$BUILD/init.info"
"$BUILD/AlgoVisionTests"
lcov --rc branch_coverage=1 -c -d "$DIR" --include "$SRC" -o "$BUILD/test.info"
lcov --rc branch_coverage=1 -a "$BUILD/init.info" -a "$BUILD/test.info" -o baseline.info
lcov --rc branch_coverage=1 --rc no_exception_branch=1 -c -d "$DIR" --include "$SRC" \
     -o "$BUILD/baseline-no-exceptions.info"

genhtml --rc branch_coverage=1 --legend baseline.info -o baseline-coverage
lcov --rc branch_coverage=1 --list baseline.info
