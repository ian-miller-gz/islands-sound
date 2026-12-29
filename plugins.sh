#!/bin/sh
set -eu

home="$(cd "$(dirname "$0")" && pwd)"
plugins="$home/plugins"
release=0.2.6
commit=b65f057200e55e2f1032a0b9139d2df2e1173576

[ -d "$plugins" ] && exit 0
part="$plugins.part"
rm -rf "$part"
git init --quiet "$part"
git -C "$part" fetch --quiet --depth 1 \
  https://github.com/ian-miller-gz/islands-sound-plugins "$commit"
git -C "$part" -c advice.detachedHead=false checkout --quiet "$commit"
mv "$part" "$plugins"
