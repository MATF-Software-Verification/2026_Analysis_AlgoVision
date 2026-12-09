#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"

BUILD=../build-unit
SRC='*/AlgoVision/AlgoVision/Source/*'
failed=0

rm -rf "$BUILD" results coverage-report combined-coverage-report
cmake -S . -B "$BUILD" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="--coverage"
cmake --build "$BUILD"

lcov -z -d "$BUILD"
lcov --rc branch_coverage=1 -c -i -d "$BUILD" --include "$SRC" -o "$BUILD/init.info"

mkdir -p results
for source in tests/tst_*.cpp; do
    name=$(basename "$source" .cpp)
    "$BUILD/$name" -o -,txt -o "results/$name.txt,txt" -o "results/$name.xml,junitxml" || failed=1
done

lcov --rc branch_coverage=1 -c -d "$BUILD" --include "$SRC" -o "$BUILD/test.info"
lcov --rc branch_coverage=1 -a "$BUILD/init.info" -a "$BUILD/test.info" -o coverage.info
lcov --rc branch_coverage=1 -a baseline.info -a coverage.info -o combined.info

genhtml --rc branch_coverage=1 --legend coverage.info -o coverage-report
genhtml --rc branch_coverage=1 --legend combined.info -o combined-coverage-report

lcov --rc branch_coverage=1 --list coverage.info
lcov --rc branch_coverage=1 --list combined.info

exit $failed
