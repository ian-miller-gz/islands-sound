#!/usr/bin/env python3
import argparse
import hashlib
import pathlib
import re
import shutil
import sys
import tarfile
import tempfile
import urllib.request
import zipfile

PACKAGES = 'https://github.com/ian-miller-gz/islands-packages/releases/download'
SOURCE = 'https://github.com/ian-miller-gz/{}/tree/{}'
OLDEST = '0.4.29'
LAUNCHER = 'cartridges/.core/launcher'
SOURCES = {'.c', '.h', '.cpp', '.hpp', '.sh', '.cmd', '.hlsl', '.glsl', '.comp', '.frag', '.vert', '.py'}
RUN = {'scheme.sh', 'scheme.cmd'}
SYSTEMS = {
  'linux': {'archive': 'islands-{}-linux-x64.tar.gz', 'hosts': ('Island', 'Reef'),
            'suffix': '', 'beside': (), 'fold': 'posix', 'other': 'windows'},
  'windows': {'archive': 'islands-{}-windows-x64.zip', 'hosts': ('islands.exe', 'Reef.exe'),
              'suffix': '.exe', 'beside': ('islands.dll',), 'fold': 'windows', 'other': 'posix'}}


def refuse(words):
  sys.exit(f'standalone.py: {words}')


def number(version):
  return tuple(int(part) for part in version.split('.'))


def row(manifest, key):
  found = re.search(rf'(?m)^{key}:[ \t]*(.+?)[ \t]*$', manifest)
  return found.group(1) if found else ''


def fetched(name, version, kept):
  file = kept / name
  if file.exists():
    return file
  data = {}
  for each in (name, name + '.sha256'):
    with urllib.request.urlopen(f'{PACKAGES}/{version}/{each}', timeout=300) as answer:
      data[each] = answer.read()
  if hashlib.sha256(data[name]).hexdigest() != data[name + '.sha256'].decode().split()[0]:
    refuse(f'{name} is not what was published')
  file.write_bytes(data[name])
  return file


def compared(archive, version, sums):
  wanted = row(sums.read_text(), re.escape(f'islands-packages/{version}/{archive.name}'))
  if not re.fullmatch('[0-9a-f]{64}', wanted):
    refuse(f'{sums.name} states no sum for {archive.name}: write it anew')
  if hashlib.sha256(archive.read_bytes()).hexdigest() != wanted:
    refuse(f'{archive.name} is not the engine this release was made for: its sum differs from {sums.name}')


def unpacked(archive, seat):
  if archive.suffix == '.zip':
    with zipfile.ZipFile(archive) as pack:
      pack.extractall(seat)
  else:
    with tarfile.open(archive) as pack:
      pack.extractall(seat, filter='data')
  return seat


def windowed(program):
  data = bytearray(program.read_bytes())
  field = int.from_bytes(data[0x3c:0x40], 'little') + 24 + 68
  if data[:2] != b'MZ' or data[field:field + 2] != b'\x03\x00':
    refuse(f'{program.name} is no console program')
  data[field] = 2
  program.write_bytes(data)


def trimmed(seat, other):
  for path in sorted(seat.rglob('*'), reverse=True):
    if path.is_file() and path.suffix in SOURCES and path.name not in RUN:
      path.unlink()
    elif path.is_dir() and (path.name == other or not any(path.iterdir())):
      shutil.rmtree(path)


def main():
  ask = argparse.ArgumentParser()
  ask.add_argument('--system', choices=SYSTEMS, required=True)
  ask.add_argument('--package', action='append', required=True, type=pathlib.Path)
  ask.add_argument('--engine', default='')
  ask.add_argument('--engines', type=pathlib.Path)
  ask.add_argument('--out', type=pathlib.Path, default=pathlib.Path('dist'))
  ask.add_argument('--edition', default='')
  ask.add_argument('--sums', type=pathlib.Path)
  said = ask.parse_args()
  system = SYSTEMS[said.system]
  if len(said.package) > 1 and not said.edition:
    refuse('several programs need --edition')

  with tempfile.TemporaryDirectory() as scratch:
    work = pathlib.Path(scratch)
    programs = []
    for package in said.package:
      leaf = re.match(r'(.+)-\d+\.\d+\.\d+-', package.name)
      if not leaf:
        refuse(f'{package.name} is no package')
      seat = unpacked(package, work / 'programs' / leaf.group(1))
      manifest = (seat / 'manifest.yaml').read_text()
      if not list((seat / system['fold']).glob('lib*')):
        refuse(f'{package.name} holds nothing for {said.system}')
      programs.append((leaf.group(1), seat, manifest))

    engine = pathlib.Path(said.engine) if said.engine else None
    if engine is None or not engine.is_file():
      version = said.engine or max(
        [OLDEST, *(row(manifest, 'islands') for _, _, manifest in programs)], key=number)
      kept = said.engines or work
      kept.mkdir(parents=True, exist_ok=True)
      engine = fetched(system['archive'].format(version), version, kept)
    version = re.search(r'\d+\.\d+\.\d+', engine.name).group(0)
    if number(version) < number(OLDEST):
      refuse(f'engine {version} reads no configs/start.yaml; {OLDEST} does')
    sums = said.sums or pathlib.Path(__file__).with_name('engine.sums')
    if said.sums or sums.exists():
      compared(engine, version, sums)
    laid = unpacked(engine, work / 'engine')
    laid = next(path.parent for path in laid.rglob('LICENSE') if (path.parent / 'build').is_dir())

    name = said.edition or row(programs[0][2], 'name')
    home = work / 'pack' / name
    (home / 'configs').mkdir(parents=True)
    host, reef = system['hosts']
    shutil.copy2(laid / 'build' / host, home / (name + system['suffix']))
    if said.system == 'windows':
      windowed(home / (name + system['suffix']))
    beside = list(system['beside'])
    if said.edition:
      beside += [host, reef]
    for each in beside:
      shutil.copy2(laid / 'build' / each, home / each)
      if each.endswith('.exe'):
        windowed(home / each)
    shutil.copytree(laid / 'assets', home / 'assets')
    for each in ('LICENSE', 'NOTICES.md'):
      shutil.copy2(laid / each, home / each)
    if said.edition:
      shutil.copytree(laid / LAUNCHER, home / LAUNCHER)
      trimmed(home / LAUNCHER, system['other'])
      own = home / LAUNCHER / 'manifest.yaml'
      own.write_text(re.sub(r'(?m)^name: .*', lambda _: f'name: {name}', own.read_text(), count=1))
      (home / 'configs' / 'edition.yaml').write_text(f'name: {name}\n')
    else:
      (home / 'configs' / 'start.yaml').write_text(f'cartridge: cartridges/{programs[0][0]}\n')

    origins = []
    for leaf, seat, manifest in programs:
      shutil.copytree(seat, home / 'cartridges' / leaf)
      trimmed(home / 'cartridges' / leaf, system['other'])
      origins.append((row(manifest, 'name'), f'islands-{leaf}', row(manifest, 'release')))
    origins.append(('Islands Engine', 'islands', version))
    if said.edition:
      carried = (laid / LAUNCHER / 'manifest.yaml').read_text()
      origins.append(('Islands Launcher', 'islands-launcher', row(carried, 'release')))
    held = re.search(r'© (\d+) (.+?) \(`LICENSE`\)', (laid / 'NOTICES.md').read_text())
    if not held:
      refuse('NOTICES.md names no holder')
    lines = [name, f'Copyright {held.group(1)}-2026 {held.group(2)}', '',
             'Free software under the GNU Affero General Public License, version 3 or',
             'later. LICENSE holds its text, and NOTICES.md names the libraries inside.',
             'The source of what is in this folder:', '']
    lines += [f'{title} {release}: {SOURCE.format(repository, release)}'
              for title, repository, release in origins]
    end = '\r\n' if said.system == 'windows' else '\n'
    (home / 'COPYRIGHT.txt').write_bytes((end.join(lines) + end).encode())

    said.out.mkdir(parents=True, exist_ok=True)
    called = re.sub(r'\s+', '-', name) + f'-{said.system}-x64'
    if said.system == 'windows':
      file = said.out / f'{called}.zip'
      with zipfile.ZipFile(file, 'w', zipfile.ZIP_DEFLATED) as pack:
        for path in sorted(home.rglob('*')):
          if path.is_file():
            pack.write(path, path.relative_to(home.parent))
    else:
      file = said.out / f'{called}.tar.gz'
      def owned(entry):
        entry.uid = entry.gid = 0
        entry.uname = entry.gname = ''
        return entry
      with tarfile.open(file, 'w:gz') as pack:
        pack.add(home, name, filter=owned)
  print(f'{file} {file.stat().st_size} bytes, engine {version}')


if __name__ == '__main__':
  main()
