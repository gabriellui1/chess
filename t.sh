#!/usr/bin/env bash
make
set -euo pipefail

repo_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shopt -s nullglob
inputs=("$repo_dir"/tests/*.in)

if ((${#inputs[@]} == 0)); then
    echo "No .in files found in tests/" >&2
    exit 1
fi

cd "$repo_dir"
for input in "${inputs[@]}"; do
    output="${input%.in}.out"
    ./chess < "$input" > "$output"
    printf 'Wrote %s\n' "${output#"$repo_dir"/}"
done