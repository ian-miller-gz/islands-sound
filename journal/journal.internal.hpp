// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <chrono>

#include <threads.hpp>

#include "journal.acts.hpp"
#include "journal.disk.hpp"
#include "journal.frame.hpp"
#include "journal.hpp"
#include "journal.ring.hpp"
#include "journal.sheet.hpp"

namespace SOUND::JOURNAL {

void sized();

void freed(Ring &ring, const Block &block);

struct Reel {
  Flag running = false;
  Whole from = 0, at = 0;
  Sound sound;
  Whole kept = 0;
  Vector<Whole> marks;
};

void struck(Vector<Byte> *into);

void drained(Reel &reel, const Whole (&marks)[FEEDS]);

void opened(Reel &reel, const Opening &opening, Whole from);

struct Work {
  Whole number = 0;
  Reel reel;
  Sheet sheet;
  Vector<Sheet> kept;
  std::chrono::steady_clock::time_point synced, refused;
};

void turned(Work &work, Flag last);

void left(Work &work);

auto home(STRING::Hot leaf) -> String;

auto berth(const String &session) -> String;

auto faulted() -> THREADS::Shared<Fault> &;

auto numbered() -> Whole;

void handed(Sound &&sound, Whole number);

void urge();

namespace SYNC {

void stand();

void ask(DISK::Handle handle);

void settle();

void shut();

}  // namespace SYNC

}  // namespace SOUND::JOURNAL
