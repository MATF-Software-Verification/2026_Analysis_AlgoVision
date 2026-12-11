#!/bin/bash
set -uo pipefail
shopt -s nullglob
cd "$(dirname "$0")"

BUILD=../build-sanitizers
failed=0

rm -rf "$BUILD" results
cmake -S . -B "$BUILD" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++ || exit 1
cmake --build "$BUILD" || exit 1

mkdir -p results
for source in ../unit_tests/tests/tst_*.cpp tests/tst_*.cpp; do
    name=$(basename "$source" .cpp)
    "$BUILD/$name" > "results/$name.txt" 2>&1 || failed=1
    printf '%-32s %s\n' "$name" "$(grep -hE '^Totals|^SUMMARY' "results/$name.txt" | tr '\n' ' ')"
done

exit $failed
