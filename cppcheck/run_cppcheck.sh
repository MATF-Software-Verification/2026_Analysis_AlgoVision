#!/bin/bash
set -uo pipefail
cd "$(dirname "$0")/.."
SRC=AlgoVision/AlgoVision
OUT=cppcheck
rm -rf "$OUT/results" "$OUT/report"
mkdir -p "$OUT/results"
INCLUDES=$(find "$SRC/Headers" -type d -printf '-I %p ')
OPTIONS="--enable=all --std=c++17 --library=qt --check-level=exhaustive --suppress=missingIncludeSystem"
cppcheck $OPTIONS $INCLUDES "$SRC/Source" 2> "$OUT/results/cppcheck.txt" > /dev/null
cppcheck $OPTIONS --xml $INCLUDES "$SRC/Source" 2> "$OUT/results/cppcheck.xml" > /dev/null
cppcheck-htmlreport --title=AlgoVision --file="$OUT/results/cppcheck.xml" --report-dir="$OUT/report" --source-dir=. > /dev/null
grep -o '\[[A-Za-z0-9_]*\]$' "$OUT/results/cppcheck.txt" | sort | uniq -c | sort -rn
