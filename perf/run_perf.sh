#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
BUILD=build-perf
OUT=perf/results
FLAMEGRAPH=perf/FlameGraph
if [ "$(cat /proc/sys/kernel/perf_event_paranoid)" -gt -1 ] || [ "$(cat /proc/sys/kernel/perf_event_max_stack)" -lt 4096 ]; then
    echo "run first:"
    echo "  echo -1 | sudo tee /proc/sys/kernel/perf_event_paranoid"
    echo "  echo 0 | sudo tee /proc/sys/kernel/kptr_restrict"
    echo "  echo 4096 | sudo tee /proc/sys/kernel/perf_event_max_stack"
    exit 1
fi
rm -rf "$OUT"
mkdir -p "$OUT"
cmake -S perf -B "$BUILD" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo > /dev/null
cmake --build "$BUILD" > /dev/null
profile() {
    name=$1
    nodes=$2
    data="$BUILD/$name.data"
    perf stat -o "$OUT/$name-stat.txt" "$BUILD/profile_algorithms" "$name" "$nodes" > /dev/null
    perf record -F 999 -g -o "$data" "$BUILD/profile_algorithms" "$name" "$nodes" > /dev/null 2>&1
    perf report -i "$data" -n --stdio --no-children -g none --max-stack 4096 > "$OUT/$name-exclusive.txt" 2> /dev/null
    perf report -i "$data" -n --stdio --children -g none --max-stack 4096 > "$OUT/$name-inclusive.txt" 2> /dev/null
    perf script -i "$data" --max-stack 4096 2> /dev/null | "$FLAMEGRAPH/stackcollapse-perf.pl" | "$FLAMEGRAPH/stackcollapse-recursive.pl" > "$OUT/$name.folded"
    "$FLAMEGRAPH/flamegraph.pl" --title "$name, $nodes nodes" "$OUT/$name.folded" > "$OUT/$name.svg"
    echo "$name ($nodes nodes): $(grep task-clock "$OUT/$name-stat.txt" | awk '{print $1}') ns, $(grep page-faults "$OUT/$name-stat.txt" | awk '{print $1}') page faults"
}
for name in bfs dfs dijkstra bellmanford tarjan; do
    profile "$name" 2000
done
profile floydwarshall 200
