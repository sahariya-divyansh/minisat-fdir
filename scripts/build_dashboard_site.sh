#!/bin/sh
set -eu

root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
output="$root/dashboard/dist"
mkdir -p "$output"
sed 's/<html lang="en">/<html lang="en" data-hosted="true">/' "$root/dashboard/index.html" > "$output/index.html"
grep -q 'data-hosted="true"' "$output/index.html"
cp "$root/dashboard/app.js" "$root/dashboard/style.css" "$root/dashboard/favicon.svg" "$output/"
cp "$root/docs/img/combined_fault.png" "$output/"
printf '%s\n' 'Built static, clearly labeled MiniSat preview in dashboard/dist'
