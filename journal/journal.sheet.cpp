// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::JOURNAL;

constexpr Whole STRIDE = Whole(8) * RATE;

auto length(const Vector<Vector<Float>> &lanes) -> Whole {
  return lanes.empty() ? 0 : lanes[0].size();
}

auto stepped(Whole from, Whole size) -> Whole {
  return std::min(size, from + ::STRIDE);
}

void heard(Vector<Byte> &into, const Reel &reel, Whole to) {
  if (to == reel.kept) return;
  Vector<Byte> entry;
  FRAME::put(entry, to - reel.kept);
  FRAME::put(entry, reel.sound.heard, reel.kept, to);
  FRAME::framed(into, FRAME::HEARD, entry);
}

void mixed(Vector<Byte> &into, const Reel &reel, Whole run, Whole to) {
  const Whole from = reel.marks[run];
  if (to == from) return;
  Vector<Byte> entry;
  FRAME::put(entry, run);
  FRAME::put(entry, reel.sound.mixed[run].source);
  FRAME::put(entry, reel.sound.mixed[run].at);
  FRAME::put(entry, to - from);
  FRAME::put(entry, reel.sound.mixed[run].lanes, from, to);
  FRAME::framed(into, FRAME::MIXED, entry);
}

}  // namespace

void SOUND::JOURNAL::flushed(Sheet &sheet, Reel &reel) {
  if (!made(sheet)) return;
  Vector<Byte> bytes = sheet.owed;
  const Whole kept = ::stepped(reel.kept, ::length(reel.sound.heard));
  ::heard(bytes, reel, kept);
  Vector<Whole> marks;
  reel.marks.resize(reel.sound.mixed.size(), 0);
  for (Whole run = 0; run < reel.sound.mixed.size(); ++run) {
    const Whole size = ::length(reel.sound.mixed[run].lanes);
    marks.push_back(::stepped(reel.marks[run], size));
    ::mixed(bytes, reel, run, marks.back());
  }
  if (bytes.empty()) return;
  const DISK::Outcome outcome = DISK::write(sheet.handle, bytes);
  if (outcome != DISK::Outcome::WELL) {
    faulted().store(refused(outcome));
    return DISK::cut(sheet.handle, sheet.size);
  }
  faulted().store(Fault::NONE);
  sheet.size += bytes.size();
  sheet.owed.clear();
  reel.kept = kept;
  reel.marks = marks;
}
