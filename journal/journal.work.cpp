// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::JOURNAL;
using Clock = std::chrono::steady_clock;

constexpr auto PLATTER = std::chrono::seconds(1);
constexpr auto RESPITE = std::chrono::seconds(1);

auto faulty() -> Flag { return faulted().load() != Fault::NONE; }

void written(Work &work, Flag forced) {
  const Clock::time_point now = Clock::now();
  if (::faulty() && !forced && now - work.refused < ::RESPITE) return;
  flushed(work.sheet, work.reel);
  if (::faulty()) work.refused = now;
  if (now - work.synced < ::PLATTER) return;
  SYNC::ask(work.sheet.handle);
  work.synced = now;
}

void entered(Work &work, const Act &act) {
  const Vector<Byte> entry(act.entry.begin(), act.entry.end());
  FRAME::framed(work.sheet.owed, FRAME::ENTRY, entry);
}

void forgotten(Work &work, const Act &) { work.reel = {}; }

void begun(Work &work, const Act &act) {
  work.number = act.number;
  begun(work.sheet, act.opening);
  opened(work.reel, act.opening, act.from);
}

void closed(Work &work, const Act &) {
  ::written(work, true);
  handed(std::move(work.reel.sound), work.number);
  work.reel = {};
}

void kept(Work &work, const Act &act) {
  const Flag left = !act.entry.empty();
  work.kept.push_back(
    left ? Sheet{.path = act.entry} : std::exchange(work.sheet, {}));
}

void refused(Work &work, const Act &) { dropped(work.sheet); }

void parted(Work &work, const Act &) {
  if (work.reel.running) ::written(work, true);
  parted(work.sheet);
  work.reel = {};
}

void spared(Work &work, const Act &) {
  for (Sheet &sheet : work.kept) parted(sheet);
  work.kept.clear();
}

void retired(Work &work, const Act &) {
  for (Sheet &sheet : work.kept) dropped(sheet);
  work.kept.clear();
}

void (*const DOINGS[])(Work &, const Act &) = {
  ::forgotten, ::begun,  ::entered, ::closed, ::kept,
  ::refused,   ::parted, ::retired, ::spared};

}  // namespace

void SOUND::JOURNAL::turned(Work &work, Flag last) {
  struck(work.reel.running ? &work.sheet.owed : nullptr);
  for (Act act; ACTS::next(act);) {
    drained(work.reel, act.marks);
    ::DOINGS[act.kind](work, act);
  }
  drained(
    work.reel, {ring(DEVICE).written.load(std::memory_order_acquire),
                ring(MIX).written.load(std::memory_order_acquire)});
  if (work.reel.running) ::written(work, last);
}

void SOUND::JOURNAL::left(Work &work) {
  parted(work.sheet);
  ::spared(work, {});
  work = {};
}
