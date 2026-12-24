// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../baton.hpp"
#include "../stretch.hpp"
#include "contour.desk.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::CONTOUR;
using DESK::Source;

struct Bench {
  Source source;
  Vector<Found> founds;
  THREADS::Shared<Flag> halted{false};
  THREADS::Signal asked{THREADS::EMPTY};
  Baton free;
  THREADS::Worker worker;
};

Bench bench;
Flag held = false, running = false, missed = false;

auto watched(Whole) -> Flag { return !::bench.halted.load(); }

void run(THREADS::Token token) {
  while (true) {
    ::bench.asked.acquire();
    if (token.stop_requested()) return;
    const Source &source = ::bench.source;
    ::bench.founds = read(
      STRETCH::stretched(
        {.path = {}, .lanes = source.lanes}, source.ratio, source.cents,
        &::bench.halted),
      ::watched);
    BATON::pass(::bench.free);
  }
}

auto idle() -> Flag {
  if (!::held) ::held = BATON::taken(::bench.free);
  return ::held;
}

void landed() {
  ::running = false;
  const Source source = std::exchange(::bench.source, Source{});
  Vector<Found> founds = std::exchange(::bench.founds, {});
  if (::bench.halted.load()) return;
  DESK::keep(source, std::move(founds));
}

void post(const Source &source) {
  if (!::bench.worker.joinable()) ::bench.worker = THREADS::Worker(::run);
  ::bench.source = source;
  ::bench.halted.store(false);
  ::held = false;
  ::running = true;
  ::bench.asked.release();
}

}  // namespace

auto SOUND::CONTOUR::DESK::found(const Source &source)
  -> const Vector<Found> * {
  if (const Vector<Found> *known = kept(source)) return known;
  if (source.unread) return nullptr;
  if (!::running && ::idle()) ::post(source);
  if (::running && ::bench.source == source) ::missed = false;
  return nullptr;
}

void SOUND::CONTOUR::DESK::tend() {
  if (::running && ::idle()) ::landed();
  if (::running && std::exchange(::missed, true)) ::bench.halted.store(true);
}

auto SOUND::CONTOUR::DESK::reading() -> Flag { return ::running; }

void SOUND::CONTOUR::DESK::close() {
  clear();
  if (!::bench.worker.joinable()) return;
  ::bench.halted.store(true);
  if (!::held) BATON::wait(::bench.free);
  ::running = false;
  ::bench.worker.request_stop();
  ::bench.asked.release();
  ::bench.worker.join();
  ::bench.worker = {};
  ::bench.source = {};
  ::bench.founds = {};
  BATON::pass(::bench.free);
  ::held = false;
}
