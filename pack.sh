#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"

name=$(just --evaluate name)
out="${1:-$name.tar.gz}"
prefix="${2:-}"

just static
just dynamic

stage=$(mktemp -d)
[[ -d "$stage" ]] || { echo "error: mktemp failed" >&2; exit 1; }
trap 'rm -rf "$stage"' EXIT

root="$stage${prefix:+/$prefix}"
mkdir -p "$root/include" "$root/lib/static" "$root/lib/dynamic"

cp -r include/. "$root/include/"
[[ -f ".build/lib${name}.a"     ]] && cp ".build/lib${name}.a"     "$root/lib/static/"
[[ -f ".build/lib${name}.so"    ]] && cp ".build/lib${name}.so"    "$root/lib/dynamic/"
[[ -f ".build/lib${name}.dylib" ]] && cp ".build/lib${name}.dylib" "$root/lib/dynamic/"

tar -czf "$out" -C "$stage" "${prefix:-.}"
echo "packed: $out"
