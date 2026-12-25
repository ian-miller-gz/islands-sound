#!/bin/sh
set -eu

home="$(cd "$(dirname "$0")" && pwd)"
plugins="$home/plugins"
release=0.2.6

[ -d "$plugins" ] && exit 0
git -c advice.detachedHead=false clone --quiet --branch "$release" \
  https://github.com/ian-miller-gz/islands-sound-plugins "$plugins"
