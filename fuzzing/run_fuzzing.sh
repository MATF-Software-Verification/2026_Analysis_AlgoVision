#!/bin/bash
set -uo pipefail
cd "$(dirname "$0")"

BUILD=../build-fuzzing
TIME=${1:-300}

rm -rf "$BUILD" results crashes
cmake -S . -B "$BUILD" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++ || exit 1
cmake --build "$BUILD" || exit 1
mkdir -p results crashes

run() {
    name=$1
    shift
    mkdir -p "$BUILD/corpus/$name"
    "$BUILD/$name" -max_total_time="$TIME" -artifact_prefix="crashes/$name-" \
        "$BUILD/corpus/$name" "$@" > "results/$name.txt" 2>&1
    echo "$name: $(grep -hE '^FUZZ CHECK FAILED|^SUMMARY|Test unit written|^Done' "results/$name.txt" | tr '\n' ' ')"
}

run fuzz_graph_file inputs
run fuzz_shortest_paths
