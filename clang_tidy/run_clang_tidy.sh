#!/bin/bash
set -uo pipefail
cd "$(dirname "$0")/.."
BUILD=build-clang-tidy
OUT=clang_tidy/results
rm -rf "$OUT"
mkdir -p "$OUT"
cmake -S AlgoVision/AlgoVision -B "$BUILD" -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_CXX_COMPILER=clang++ > /dev/null
cmake --build "$BUILD" --target AlgoVision_autogen > /dev/null
run-clang-tidy -p "$BUILD" -quiet 'AlgoVision/AlgoVision/Source/.*' > "$OUT/clang-tidy.txt" 2>&1
grep -E "(warning|error): " "$OUT/clang-tidy.txt" | sort -u | sed "s|$PWD/AlgoVision/AlgoVision/||; s/,-warnings-as-errors//" > "$OUT/findings.txt"
grep -oE '\[[a-z0-9.,-]+\]$' "$OUT/findings.txt" | sort | uniq -c | sort -rn > "$OUT/summary.txt"
cat "$OUT/summary.txt"
echo "total: $(wc -l < "$OUT/findings.txt")"
