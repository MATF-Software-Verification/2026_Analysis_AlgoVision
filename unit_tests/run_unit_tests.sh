#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"

BUILD=../build-unit
BASELINE_BUILD=../build-baseline
SRC='*/AlgoVision/AlgoVision/Source/*'
failed=0

rm -rf "$BUILD" coverage-report coverage-no-exceptions-report combined-coverage-report combined-no-exceptions-report
cmake -S . -B "$BUILD" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="--coverage"
cmake --build "$BUILD"

lcov -z -d "$BUILD"
lcov --rc branch_coverage=1 -c -i -d "$BUILD" --include "$SRC" -o "$BUILD/init.info"

for source in tests/tst_*.cpp; do
    name=$(basename "$source" .cpp)
    "$BUILD/$name" || failed=1
done

lcov --rc branch_coverage=1 -c -d "$BUILD" --include "$SRC" -o "$BUILD/test.info"
lcov --rc branch_coverage=1 -a "$BUILD/init.info" -a "$BUILD/test.info" -o coverage.info
lcov --rc branch_coverage=1 --rc no_exception_branch=1 -c -d "$BUILD" --include "$SRC" \
     -o coverage-no-exceptions.info

lcov --rc branch_coverage=1 -a baseline.info -a coverage.info -o combined.info
lcov --rc branch_coverage=1 -a "$BASELINE_BUILD/baseline-no-exceptions.info" \
     -a coverage-no-exceptions.info -o combined-no-exceptions.info

genhtml --rc branch_coverage=1 --legend coverage.info -o coverage-report
genhtml --rc branch_coverage=1 --legend coverage-no-exceptions.info -o coverage-no-exceptions-report
genhtml --rc branch_coverage=1 --legend combined.info -o combined-coverage-report
genhtml --rc branch_coverage=1 --legend combined-no-exceptions.info -o combined-no-exceptions-report

lcov --rc branch_coverage=1 --list coverage.info
lcov --rc branch_coverage=1 --list coverage-no-exceptions.info
lcov --rc branch_coverage=1 --list combined.info
lcov --rc branch_coverage=1 --list combined-no-exceptions.info

exit $failed
