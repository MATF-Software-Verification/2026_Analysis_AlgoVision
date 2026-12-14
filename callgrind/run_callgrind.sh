#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
BUILD=build-callgrind
OUT=callgrind/results
rm -rf "$OUT"
mkdir -p "$OUT"
cmake -S callgrind -B "$BUILD" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo > /dev/null
cmake --build "$BUILD" > /dev/null
profile() {
    name=$1
    nodes=$2
    valgrind --tool=callgrind --callgrind-out-file="$OUT/callgrind.out.$name" \
        "$BUILD/profile_algorithms" "$name" "$nodes" > "$OUT/$name.log" 2>&1
    callgrind_annotate "$OUT/callgrind.out.$name" > "$OUT/$name-exclusive.txt"
    callgrind_annotate --inclusive=yes "$OUT/callgrind.out.$name" > "$OUT/$name-inclusive.txt"
    echo "$name ($nodes nodes): $(grep '^summary' "$OUT/callgrind.out.$name" | cut -d' ' -f2) Ir"
}
for name in bfs dfs dijkstra bellmanford tarjan; do
    profile "$name" 2000
done
profile floydwarshall 100
