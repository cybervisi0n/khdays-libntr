#!/usr/bin/env bash
set -euo pipefail

version=0.1.3
archive=metroskrew-linux.tar.xz
sha256=2fec5ba308690a25157afc532ed87411a413501d43d85892ae4bfb9eb3975790
repo_dir=$(cd -- "$(dirname -- "$0")/.." && pwd)
install_dir="$repo_dir/tools/metroskrew"

if [[ -x "$install_dir/bin/mwccarm-3.0-139.exe" &&
      -x "$install_dir/bin/mwldarm-2.0-87.exe" ]]; then
    exit 0
fi
if [[ -e "$install_dir" || -L "$install_dir" ]]; then
    printf 'Incomplete metroSkrew installation at %s. Move it before retrying.\n' "$install_dir" >&2
    exit 1
fi

mkdir -p -- "$repo_dir/tools"
work_dir=$(mktemp -d "$repo_dir/tools/.metroskrew.XXXXXX")
trap 'rm -rf -- "$work_dir"' EXIT

curl --fail --location --retry 2 --output "$work_dir/$archive" \
    "https://github.com/mid-kid/metroskrew/releases/download/$version/$archive"
printf '%s  %s\n' "$sha256" "$work_dir/$archive" | sha256sum --check --status
tar -xJf "$work_dir/$archive" -C "$work_dir"
test -x "$work_dir/metroskrew/bin/mwccarm-3.0-139.exe"
test -x "$work_dir/metroskrew/bin/mwldarm-2.0-87.exe"
mv -nT -- "$work_dir/metroskrew" "$install_dir"
printf 'Installed metroSkrew %s in %s\n' "$version" "$install_dir"
