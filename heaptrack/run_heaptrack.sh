#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
BUILD=build-heaptrack
OUT=heaptrack/results
FLAMEGRAPH=perf/FlameGraph
rm -rf "$OUT"
mkdir -p "$OUT"
cmake -S callgrind -B "$BUILD" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo > /dev/null
cmake --build "$BUILD" > /dev/null
profile() {
    name=$1
    nodes=$2
    run="$name-$nodes"
    data="$BUILD/$run"
    for attempt in $(seq 10); do
        rm -f "$data.zst"
        heaptrack --record-only -o "$data" "$BUILD/profile_algorithms" "$name" "$nodes" > "$OUT/$run.log" 2>&1 || true
        if grep -q "steps$" "$OUT/$run.log"; then
            break
        fi
        echo "$run: heaptrack crashed, attempt $attempt"
    done
    if ! grep -q "steps$" "$OUT/$run.log"; then
        echo "$run: no successful run"
        exit 1
    fi
    heaptrack_print -l 1 --flamegraph-cost-type allocations -F "$data-allocations.folded" "$data.zst" > "$OUT/$run.txt"
    heaptrack_print -p 0 -a 0 -T 0 -l 0 --flamegraph-cost-type peak -F "$data-peak.folded" "$data.zst" > /dev/null
    "$FLAMEGRAPH/stackcollapse-recursive.pl" "$data-allocations.folded" | "$FLAMEGRAPH/flamegraph.pl" --title "$name, $nodes nodes, allocations" --colors mem --countname allocations > "$OUT/$run-allocations.svg"
    "$FLAMEGRAPH/stackcollapse-recursive.pl" "$data-peak.folded" | "$FLAMEGRAPH/flamegraph.pl" --title "$name, $nodes nodes, peak memory" --colors mem --countname bytes > "$OUT/$run-peak.svg"
    echo "$run: $(grep '^calls to allocation functions' "$OUT/$run.txt" | awk '{print $5}') allocations, peak $(grep '^peak heap' "$OUT/$run.txt" | awk '{print $5}'), leaked $(grep '^total memory leaked' "$OUT/$run.txt" | awk '{print $4}'), attempts $attempt"
}
if [ "${1:-}" = "quick" ]; then
    profile bfs 2000
    profile dfs 500
    profile dfs 1000
    exit 0
fi
for name in bfs dijkstra bellmanford; do
    profile "$name" 2000
done
profile floydwarshall 200
profile dfs 1000
profile dfs 2000
profile tarjan 2000
