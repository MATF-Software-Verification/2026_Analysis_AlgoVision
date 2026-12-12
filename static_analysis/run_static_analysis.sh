#!/bin/bash
set -uo pipefail
cd "$(dirname "$0")/.."

BUILD=build-static-analysis
OUT=static_analysis

rm -rf "$BUILD" "$OUT/reports" "$OUT/results"
mkdir -p "$OUT/reports" "$OUT/results"
scan-build cmake -S AlgoVision/AlgoVision -B "$BUILD" -G Ninja -DCMAKE_BUILD_TYPE=Debug || exit 1

analyze() {
    name=$1
    shift
    scan-build -o "$OUT/reports/$name" --exclude "$PWD/$BUILD" "$@" \
        cmake --build "$BUILD" --target AlgoVision --clean-first > "$OUT/results/$name.txt" 2>&1
    echo "$name: $(grep -E 'bugs? found' "$OUT/results/$name.txt")"
}

analyze default
analyze extra -enable-checker alpha,optin,security \
    -analyzer-config aggressive-binary-operation-simplification=true
