// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../baton.hpp"
#include "commands.export.hpp"

namespace {
using namespace SOUND;

struct Desk {
  COMMANDS::EXPORTS::Paper paper;
  Vector<Vector<Float>> lanes;
  COMMANDS::Export told;
  Baton finished{.back = THREADS::Signal{THREADS::EMPTY}, .given = false};
  THREADS::Shared<Flag> halted{false};
  THREADS::Worker worker;
};

Desk desk;
Flag stands = false;

auto halted() -> Flag { return ::desk.halted.load(); }

void work() {
  ::desk.told =
    COMMANDS::EXPORTS::written(::desk.paper, ::desk.lanes, ::halted);
  ::desk.lanes = {};
  BATON::pass(::desk.finished);
}

}  // namespace

void SOUND::COMMANDS::EXPORTS::PAPER::begin(
  const Paper &paper, Vector<Vector<Float>> lanes) {
  ::desk.paper = paper;
  ::desk.lanes = std::move(lanes);
  ::desk.halted.store(false);
  ::stands = true;
  ::desk.worker = THREADS::Worker(::work);
}

auto SOUND::COMMANDS::EXPORTS::PAPER::standing() -> Flag { return ::stands; }

void SOUND::COMMANDS::EXPORTS::PAPER::cancel() { ::desk.halted.store(true); }

auto SOUND::COMMANDS::EXPORTS::PAPER::ended(Export &told, Flag wait) -> Flag {
  if (!::stands) return false;
  if (wait)
    BATON::wait(::desk.finished);
  else if (!BATON::taken(::desk.finished))
    return false;
  ::desk.worker.join();
  told = std::exchange(::desk.told, Export{});
  ::stands = false;
  return true;
}
