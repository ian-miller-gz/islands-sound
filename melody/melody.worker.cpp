// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../baton.hpp"
#include "melody.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

struct Bench {
  Vector<Vector<Float>> lanes;
  Line line;
  THREADS::Shared<Whole> done{0};
  THREADS::Shared<Flag> halted{false};
  THREADS::Signal asked{THREADS::EMPTY};
  Baton free;
  THREADS::Worker worker;
};

Bench bench;
Flag held = false, running = false;

auto watched(Whole done) -> Flag {
  ::bench.done.store(done);
  return !::bench.halted.load();
}

void run(THREADS::Token token) {
  while (true) {
    ::bench.asked.acquire();
    if (token.stop_requested()) return;
    ::bench.line = read(::bench.lanes, ::watched);
    BATON::pass(::bench.free);
  }
}

auto idle() -> Flag {
  if (!::held) ::held = BATON::taken(::bench.free);
  return ::held;
}

}  // namespace

auto SOUND::MELODY::DESK::idle() -> Flag { return !::running && ::idle(); }

auto SOUND::MELODY::DESK::begin(Vector<Vector<Float>> &&lanes) -> Flag {
  if (!idle()) return false;
  if (!::bench.worker.joinable()) ::bench.worker = THREADS::Worker(::run);
  ::bench.lanes = std::move(lanes);
  ::bench.done.store(0);
  ::bench.halted.store(false);
  ::held = false;
  ::running = true;
  ::bench.asked.release();
  return true;
}

auto SOUND::MELODY::DESK::ended(Line &line) -> Flag {
  if (!::running || !::idle()) return false;
  ::running = false;
  ::bench.lanes.clear();
  line = std::exchange(::bench.line, Line{});
  return true;
}

auto SOUND::MELODY::DESK::done() -> Whole { return ::bench.done.load(); }

void SOUND::MELODY::DESK::cancel() {
  ::bench.halted.store(true);
  ::running = false;
}

void SOUND::MELODY::DESK::close() {
  if (!::bench.worker.joinable()) return;
  cancel();
  if (!::held) BATON::wait(::bench.free);
  ::bench.worker.request_stop();
  ::bench.asked.release();
  ::bench.worker.join();
  ::bench.worker = {};
  ::bench.lanes.clear();
  ::bench.line = {};
  BATON::pass(::bench.free);
  ::held = false;
}
