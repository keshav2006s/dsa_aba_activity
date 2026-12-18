#!/usr/bin/env bash
# Compiles every solution.c and checks each tests/tcN.in against tests/tcN.out.
cd "$(dirname "$0")" || exit 1
pass=0; fail=0
tmp=$(mktemp -d)
for dir in 0*/P*/; do
    [ -f "${dir}solution.c" ] || continue
    name=$(basename "$dir")
    if ! gcc -Wall -Wextra -std=c99 -o "$tmp/sol" "${dir}solution.c" 2> "$tmp/err"; then
        echo "COMPILE ERROR  $name"; cat "$tmp/err"
        for _ in "${dir}"tests/tc*.in; do fail=$((fail + 1)); done
        continue
    fi
    for in in "${dir}"tests/tc*.in; do
        expected="${in%.in}.out"
        if "$tmp/sol" < "$in" 2> /dev/null | diff -q - "$expected" > /dev/null; then
            pass=$((pass + 1)); echo "PASS  $name  $(basename "$in" .in)"
        else
            fail=$((fail + 1)); echo "FAIL  $name  $(basename "$in" .in)"
        fi
    done
done
rm -rf "$tmp"
echo
echo "Passed: $pass Failed: $fail"
[ "$fail" -eq 0 ]
