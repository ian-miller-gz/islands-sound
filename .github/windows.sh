#!/usr/bin/env bash
set -euo pipefail
packages="https://github.com/ian-miller-gz/islands-packages/releases/download"
engine="" bundle="." ref=HEAD out="" try=0
while [[ $# -gt 0 ]]; do
  case "$1" in
    --engine) engine="$2"; shift 2 ;;
    --bundle) bundle="$2"; shift 2 ;;
    --ref) ref="$2"; shift 2 ;;
    --out) out="$2"; shift 2 ;;
    --try) try=1; shift ;;
    *) echo "windows.sh: unknown argument $1" >&2; exit 2 ;;
  esac
done
refuse() { echo "windows.sh: $1" >&2; exit 1; }
[[ -f "$engine/cartridges/build.sh" ]] || refuse "--engine wants a checkout of the engine"
engine="$(cd "$engine" && pwd)"; bundle="$(cd "$bundle" && pwd)"
out="${out:-$bundle/dist}"; mkdir -p "$out"; out="$(cd "$out" && pwd)"
command -v x86_64-w64-mingw32-g++ >/dev/null || refuse "no x86_64-w64-mingw32-g++ on PATH (llvm-mingw)"
PATH="$PATH:$(dirname "$(readlink -f "$(command -v x86_64-w64-mingw32-g++)")")"
command -v gendef >/dev/null || refuse "no gendef beside the compiler (llvm-mingw)"

manifest="$(git -C "$bundle" show "$ref:manifest.yaml")"
row() { sed -n "s/^$1:[[:space:]]*//p" <<<"$manifest" | head -1; }
home="$(git -C "$bundle" remote get-url origin 2>/dev/null || echo "$bundle")"
home="${home%/}"; home="${home##*/}"; home="${home%.git}"; leaf="${home#islands-}"
release="$(row release)" islands="$(row islands)"
entry="$(sed -n '/^platforms:/,$p' <<<"$manifest" | sed -n '/^  windows:/,/^  [a-z]/s/^    entry:[[:space:]]*//p' | head -1)"
[[ -n "$leaf" && -n "$release" && -n "$islands" ]] || refuse "the manifest lacks release: or islands:"
[[ -n "$entry" ]] || refuse "the manifest has no platforms: windows: entry: row"
grep -qE '^  platform:.*windows' <<<"$manifest" || refuse "engine: platform: does not list windows"

file="islands-$islands-windows-x64.zip" wanted=""
sums="$(git -C "$bundle" show "$ref:.github/engine.sums" 2>/dev/null || true)"
if [[ -n "$sums" ]]; then
  wanted="$(sed -n "s|^islands-packages/$islands/$file: ||p" <<<"$sums")"
  [[ "$wanted" =~ ^[0-9a-f]{64}$ ]] || refuse ".github/engine.sums states no sum for $file: write it anew"
  grep -qxF "islands-packages/$islands/commit: $(git -C "$engine" rev-parse HEAD)" <<<"$sums" ||
    refuse "$engine is not at the commit of $islands that .github/engine.sums names"
fi

work="$(mktemp -d "${TMPDIR:-/tmp}/windows.XXXXXX")"
seated="$engine/cartridges/$leaf"
[[ ! -e "$seated" ]] || refuse "$seated is taken"
trap 'rm -rf "$work" "$seated"' EXIT

echo "== the published engine $islands"
seat="$engine/build/windows/outputs"
stands="$islands${wanted:+ $wanted}"
if [[ "$(cat "$seat/published" 2>/dev/null)" != "$stands" ]]; then
  for name in "$file" "$file.sha256"; do
    curl -fsSL --retry 3 -o "$work/$name" "$packages/$islands/$name" || refuse "no $name at $packages/$islands"
  done
  (cd "$work" && sha256sum -c --quiet "$file.sha256") || refuse "$file is not what was published"
  [[ -z "$wanted" || "$(sha256sum "$work/$file" | cut -d' ' -f1)" == "$wanted" ]] ||
    refuse "$file is not the engine this release was made for: its sum differs from .github/engine.sums"
  unzip -q "$work/$file" -d "$work/published"
  mkdir -p "$seat"
  cp "$work/published/islands/build/"islands.{exe,dll} "$seat/"
  (cd "$work" && gendef "$seat/islands.dll" >/dev/null 2>&1 && x86_64-w64-mingw32-dlltool \
    -m i386:x86-64 -D islands.dll -d islands.def -l "$seat/libislands.dll.a")
  echo "$stands" > "$seat/published"
fi
python="$engine/.venv/bin/python3"; [[ -x "$python" ]] || python=python3
(cd "$engine" && "$python" -c "from make.make import Make; from make.preprocessor import Preprocessor; Preprocessor(Make(configuration='windows-ship')).generate()") > "$work/render.log" 2>&1 ||
  { tail -5 "$work/render.log" >&2; refuse "the engine's settings do not render"; }

if git -C "$bundle" grep -q 'STORE::open' "$ref" -- '*.cpp'; then
  echo "== the engine's storage"
  (cd "$engine"
   [[ -f libs/windows/release/sqlite/libsqlite3.a ]] || libs/recipes/sqlite.sh release windows
   zone="$(sed -n 's/^[[:space:]]*SR_PROFILE:[[:space:]]*SR_\([A-Z]*\).*/\L\1/p' configs/make.yaml | head -1)"
   [[ -f "libs/windows/$zone/sqlite/libsqlite3.a" ]] || {
     mkdir -p "libs/windows/$zone"; cp -r libs/windows/release/sqlite "libs/windows/$zone/"; }
   mkdir -p "$work/store" "$seat/src/store"
   flags=(-std=c++23 -O2 -DNDEBUG -D_WIN32_WINNT=0x0A00 -DWIN32_LEAN_AND_MEAN
          -I build/include -isystem libs/windows/release/sqlite/include)
   while IFS= read -r folder; do flags+=(-isystem "$folder"); done < <(
     find src -name '*.hpp' -exec dirname {} \; | sort -u; echo src; echo src/core)
   while IFS= read -r row; do flags+=(-I "$row"); done < <(
     sed -n '/^includes:/,/^[a-z]/s/^[[:space:]]*-[[:space:]]*//p' configs/make.yaml)
   for unit in src/store/sqlite/*.cpp; do
     x86_64-w64-mingw32-g++ "${flags[@]}" -c "$unit" -o "$work/store/$(basename "$unit").o"
   done
   rm -f "$seat/src/store/libstore.a"
   x86_64-w64-mingw32-ar rcs "$seat/src/store/libstore.a" "$work/store/"*.o) > "$work/store.log" 2>&1 ||
    { tail -30 "$work/store.log" >&2; refuse "the engine's storage does not build"; }
fi

echo "== compile $leaf $release"
mkdir -p "$work/$leaf"
git -C "$bundle" archive "$ref" | tar -C "$work/$leaf" -xf -
rm -rf "$work/$leaf/tests" "$work/$leaf/.github" "$work/$leaf/.gitignore"
cp -r "$work/$leaf" "$seated"
log="$out/$leaf.windows.log"
(cd "$engine" && cartridges/build.sh --optimized "cartridges/$leaf" windows) > "$log" 2>&1 ||
  { grep -E 'error' "$log" | head -40 >&2; refuse "it does not build: $log"; }
mkdir -p "$work/$leaf/windows"
cp "$seated/windows/$entry" "$work/$leaf/windows/"
x86_64-w64-mingw32-strip --strip-unneeded "$work/$leaf/windows/$entry"

if [[ "$try" = 1 ]]; then
  echo "== try"
  root="$work/islands"; mkdir -p "$root/build" "$root/cartridges" "$work/home"
  cp "$seat/islands.exe" "$seat/islands.dll" "$root/build/"
  cp -r "$engine/assets" "$root/"; cp -r "$work/$leaf" "$root/cartridges/"
  export WINEPREFIX="${WINEPREFIX:-$work/wine}" WINEDEBUG=-all
  home="$(winepath -w "$work/home")"
  (cd "$root/build" && XDG_STATE_HOME="$home" XDG_DATA_HOME="$home" SDL_AUDIO_DRIVER=dummy \
    timeout 100 wine islands.exe --cartridge "cartridges/$leaf" --frames 60 --visible 0 \
    --overlay 0 --window console=0) > "$work/run.log" 2>&1 || true
  grep -q 'Cartridge bound' "$work/run.log" && grep -q 'Close successful' "$work/run.log" ||
    { tail -20 "$work/run.log" >&2; refuse "it does not run"; }
  echo "bound, drew 60 frames and closed"
fi

echo "== pack"
zip="$out/$leaf-$release-windows-x64.zip"; rm -f "$zip"
(cd "$work/$leaf" && find . -type f | sed 's|^\./||' | sort | zip -q -0 -X "$zip" -@)
echo "$zip $(stat -c %s "$zip") bytes"
