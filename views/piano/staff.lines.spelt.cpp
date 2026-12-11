// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "piano.internal.hpp"
#include "piano.staff.hpp"

namespace {
using namespace SOUND;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;

Key keyed;
Vector<STAFF::Line> spelt;
Vector<Whole> signs;

}  // namespace

auto SOUND::VIEWS::ROLL::STAFF::pitched(const Key &key) -> Vector<Line> {
  const Flag same = key.tonic == ::keyed.tonic && key.scale == ::keyed.scale;
  if (same && !::spelt.empty()) return ::spelt;
  ::keyed = key;
  ::spelt.clear();
  ::signs.assign(HIGHEST + 1, NONE);
  for (Whole pitch = 0; pitch <= HIGHEST; ++pitch) {
    const Spelt note = spelled(key, pitch);
    ::spelt.push_back({note.place, pitch, note.name});
    ::signs[pitch] = note.sign;
  }
  std::ranges::stable_sort(::spelt, [](const Line &one, const Line &two) {
    if (one.place != two.place) return one.place < two.place;
    return (::signs[one.note] == NONE) > (::signs[two.note] == NONE);
  });
  return ::spelt;
}

auto SOUND::VIEWS::ROLL::STAFF::accidental(Whole pitch) -> Whole {
  return pitch < ::signs.size() ? ::signs[pitch] : NONE;
}
