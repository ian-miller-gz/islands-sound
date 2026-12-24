// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "cache.internal.hpp"

namespace {
using namespace SOUND;
using CACHE::Bits;
using CACHE::Kept;
namespace fs = std::filesystem;

constexpr Bits SHARE = 10;

auto most(Bits free) -> Bits {
  return std::min(CACHE::GET::limit(), free / ::SHARE);
}

void shed(Vector<Kept> &files, Bits held, Bits free) {
  std::ranges::sort(files, {}, &Kept::used);
  std::error_code slip;
  for (const Kept &file : files) {
    if (held <= ::most(free)) return;
    fs::remove(file.path, slip);
    if (slip) continue;
    held -= file.size;
    free += file.size;
  }
}

}  // namespace

auto SOUND::CACHE::roomy(Bits need) -> Flag {
  std::error_code slip;
  const fs::space_info disk = fs::space(home(), slip);
  if (slip) return false;
  Vector<Kept> files = kept();
  Bits held = 0;
  for (const Kept &file : files) held += file.size;
  const Bits free = disk.available;
  if (free + held < need || need > ::most(free + held - need)) return false;
  ::shed(files, held + need, free > need ? free - need : 0);
  return true;
}

void SOUND::CACHE::emptied() {
  std::error_code slip;
  for (const Kept &file : kept()) fs::remove(file.path, slip);
}
