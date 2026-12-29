#!/usr/bin/env bash
set -euo pipefail
packages="https://github.com/ian-miller-gz/islands-packages/releases/download"
newest=2.39  # the glibc of Ubuntu 24.04, as in check.sh
bundle="." ref=HEAD out="" engines="" try=0
while [[ $# -gt 0 ]]; do
  case "$1" in
    --bundle) bundle="$2"; shift 2 ;;
    --ref) ref="$2"; shift 2 ;;
    --out) out="$2"; shift 2 ;;
    --engines) engines="$2"; shift 2 ;;
    --try) try=1; shift ;;
    *) echo "bundle.sh: unknown argument $1" >&2; exit 2 ;;
  esac
done
refuse() { echo "bundle.sh: $1" >&2; exit 1; }
bundle="$(cd "$bundle" && pwd)"
out="${out:-$bundle/dist}"; mkdir -p "$out"; out="$(cd "$out" && pwd)"
[[ -z "$engines" ]] || { mkdir -p "$engines"; engines="$(cd "$engines" && pwd)"; }

manifest="$(git -C "$bundle" show "$ref:manifest.yaml")"
row() { sed -n "s/^$1:[[:space:]]*//p" <<<"$manifest" | head -1; }
home="$(git -C "$bundle" remote get-url origin 2>/dev/null || echo "$bundle")"
home="${home%/}"; home="${home##*/}"; home="${home%.git}"; leaf="${home#islands-}"
release="$(row release)" islands="$(row islands)" entry="$(row entry)"
[[ -n "$leaf" && -n "$release" && -n "$islands" && -n "$entry" ]] || refuse "the manifest lacks entry:, release: or islands:"

work="$(mktemp -d "${TMPDIR:-/tmp}/bundle.XXXXXX")"
trap 'rm -rf "$work"' EXIT

file="islands-$islands-linux-x64.tar.gz"
kept="${engines:-$work}"
if [[ ! -f "$kept/$file" ]]; then
  echo "== the published engine $islands"
  for name in "$file.sha256" "$file"; do
    curl -fsSL --retry 3 -o "$work/$name.part" "$packages/$islands/$name" || refuse "no $name at $packages/$islands"
  done
  [[ "$(cut -d' ' -f1 "$work/$file.sha256.part")" == "$(sha256sum "$work/$file.part" | cut -d' ' -f1)" ]] ||
    refuse "$file is not what was published"
  mv "$work/$file.part" "$kept/$file"
fi

sums="$(git -C "$bundle" show "$ref:.github/engine.sums" 2>/dev/null || true)"
if [[ -n "$sums" ]]; then
  wanted="$(sed -n "s|^islands-packages/$islands/$file: ||p" <<<"$sums")"
  [[ "$wanted" =~ ^[0-9a-f]{64}$ ]] || refuse ".github/engine.sums states no sum for $file: write it anew"
  [[ "$(sha256sum "$kept/$file" | cut -d' ' -f1)" == "$wanted" ]] ||
    refuse "$file is not the engine this release was made for: its sum differs from .github/engine.sums"
fi

tar -xzf "$kept/$file" -C "$work"
engine="$work/islands"
[[ -f "$engine/cartridges/build.sh" ]] || refuse "$file holds no cartridges/build.sh"

echo "== compile $leaf $release"
mkdir -p "$work/$leaf"
git -C "$bundle" archive "$ref" | tar -C "$work/$leaf" -xf -
rm -rf "$work/$leaf/tests" "$work/$leaf/.github" "$work/$leaf/.gitignore"
seated="$engine/cartridges/$leaf"
cp -r "$work/$leaf" "$seated"
log="$out/$leaf.linux.log"
(cd "$engine" && cartridges/build.sh --optimized "cartridges/$leaf") > "$log" 2>&1 ||
  { grep -E 'error' "$log" | head -40 >&2; refuse "it does not build: $log"; }
library="$work/$leaf/posix/$entry"
mkdir -p "${library%/*}"
cp "$seated/posix/$entry" "$library"
strip --strip-unneeded "$library"

echo "== check"
asked="$(objdump -T "$library" | grep -oE 'GLIBC_[0-9.]+' | sort -Vu | tail -1)"
[[ "$(printf '%s\nGLIBC_%s\n' "$asked" "$newest" | sort -V | tail -1)" == "GLIBC_$newest" ]] ||
  refuse "$entry asks for $asked, newer than $newest: build it on Ubuntu 24.04"
if [[ -f "$seated/plugins.sh" ]]; then
  [[ -d "$seated/plugins/.git" ]] || refuse "plugins.sh fetched nothing"
  parts="$(find "$engine/build/bundles" -path "*/$leaf*/plugins/*" -name '*.o' | wc -l)"
  [[ "$parts" -gt 0 ]] || refuse "the plug-ins were not compiled in"
  echo "$parts plug-in units compiled in"
fi
echo "$entry $(stat -c %s "$library") bytes, needs $asked"

if [[ "$try" = 1 ]]; then
  echo "== try"
  rm -rf "$seated"; cp -r "$work/$leaf" "$seated"
  screen=(); [[ -n "${DISPLAY:-}${WAYLAND_DISPLAY:-}" ]] || screen=(xvfb-run -a)
  (cd "$engine" && HOME="$work/home" XDG_STATE_HOME="$work/home" XDG_DATA_HOME="$work/home" \
    SDL_AUDIO_DRIVER=dummy "${screen[@]}" timeout 100 build/Island --cartridge "cartridges/$leaf" \
    --frames 60 --visible 0) > "$work/run.log" 2>&1 || true
  grep -q 'Cartridge bound' "$work/run.log" && grep -q 'Close successful' "$work/run.log" ||
    { tail -20 "$work/run.log" >&2; refuse "it does not run"; }
  echo "bound, drew 60 frames and closed"
fi

echo "== pack"
zip="$out/$leaf-$release-linux-x64.zip"; rm -f "$zip"
(cd "$work/$leaf" && find . -type f | sed 's|^\./||' | sort | python3 -c '
import sys, zipfile
with zipfile.ZipFile(sys.argv[1], "w", zipfile.ZIP_STORED) as pack:
  for name in sys.stdin.read().splitlines():
    pack.write(name)
' "$zip")
echo "$zip $(stat -c %s "$zip") bytes"
