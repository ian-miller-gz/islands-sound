// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <utility>

#include "../baton.hpp"
#include "inventory.internal.hpp"

namespace {
using namespace SOUND;

struct Desk {
  String path;
  Samples lanes;
  Flag wrote = false;
  THREADS::Signal asked{THREADS::EMPTY};
  Baton free;
  THREADS::Worker worker;
};

Desk desk;
Flag held = false, running = false;
Vector<Samples> refused;

void run(THREADS::Token token) {
  while (true) {
    ::desk.asked.acquire();
    if (token.stop_requested()) return;
    ::desk.wrote = INVENTORY::written(::desk.lanes, ::desk.path);
    BATON::pass(::desk.free);
  }
}

auto idle() -> Flag { return ::held = ::held || BATON::taken(::desk.free); }

template <typename Fits>
auto first(Fits fits) -> Take * {
  for (Stock &stock : INVENTORY::standing().stocks)
    if (INVENTORY::loose(stock) && fits(stock.take.lanes)) return &stock.take;
  return nullptr;
}

void landed() {
  ::running = false;
  Take *take =
    ::first([](const Samples &lanes) { return lanes.same(::desk.lanes); });
  std::error_code slip;
  if (take != nullptr && ::desk.wrote)
    take->path = ::desk.path;
  else
    std::filesystem::remove(::desk.path, slip);
  if (take != nullptr && !::desk.wrote) ::refused.push_back(::desk.lanes);
  ::desk.lanes = {};
}

void post(const String &session, const Take &take) {
  if (!::desk.worker.joinable()) ::desk.worker = THREADS::Worker(::run);
  ::desk.path = INVENTORY::berth(session);
  ::desk.lanes = take.lanes;
  ::held = false;
  ::running = true;
  ::desk.asked.release();
}

}  // namespace

void SOUND::INVENTORY::HOUSING::tend() {
  if (::running && ::idle()) ::landed();
}

auto SOUND::INVENTORY::HOUSING::owed(const String &session) -> Flag {
  if (::running) return true;
  const Take *next = ::first([](const Samples &lanes) {
    return std::ranges::none_of(
      ::refused, [&](const Samples &one) { return one.same(lanes); });
  });
  if (next == nullptr) return ::refused.clear(), false;
  if (::idle()) ::post(session, *next);
  return true;
}

void SOUND::INVENTORY::HOUSING::wait() {
  if (!::running) return;
  if (!std::exchange(::held, true)) BATON::wait(::desk.free);
  ::landed();
}

void SOUND::INVENTORY::HOUSING::close() {
  wait();
  ::refused.clear();
  if (!::desk.worker.joinable()) return;
  ::desk.worker.request_stop();
  ::desk.asked.release();
  ::desk.worker.join();
  ::desk.worker = {};
}
