// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <utility>

#include "../baton.hpp"
#include "../peaks.hpp"
#include "timeline.doors.hpp"
#include "timeline.reading.internal.hpp"

namespace {
using namespace SOUND;

struct Desk {
  Take take;
  PEAKS::Level level;
  THREADS::Signal asked{THREADS::EMPTY};
  THREADS::Shared<Flag> halt{false};
  Baton free;
  THREADS::Worker worker;
};

Desk desk;
Flag held = false, running = false;
Whole count = 0;

void filled(Take &take, PEAKS::Level &level) {
  if (INVENTORY::opened(take.path, take, &::desk.halt)[0] != '\0')
    take.lanes = {};
  level = PEAKS::level(take);
}

void run(THREADS::Token token) {
  while (true) {
    ::desk.asked.acquire();
    if (token.stop_requested()) return;
    ::filled(::desk.take, ::desk.level);
    BATON::pass(::desk.free);
  }
}

auto idle() -> Flag { return ::held = ::held || BATON::taken(::desk.free); }

void brought(const Take &take, const PEAKS::Level &level) {
  ++::count;
  for (const Whole stock : INVENTORY::arrived(take)) PEAKS::keep(stock, level);
}

void landed() {
  ::running = false;
  const Take take = std::exchange(::desk.take, Take{});
  ::brought(take, std::exchange(::desk.level, PEAKS::Level{}));
}

void post(const String &path) {
  if (!::desk.worker.joinable()) ::desk.worker = THREADS::Worker(::run);
  ::desk.take = {.path = path, .lanes = {}};
  ::held = false;
  ::running = true;
  ::desk.asked.release();
}

}  // namespace

void SOUND::TIMELINE::READING::tend(Whole head) {
  if (::running && ::idle()) ::landed();
  if (::running || !::idle()) return;
  if (const String path = next(head); !path.empty()) ::post(path);
}

void SOUND::TIMELINE::READING::need(Whole stock) {
  const Take &wanted = INVENTORY::held().stocks[stock].take;
  if (!wanted.unread) return;
  if (::running && ::desk.take.path == wanted.path) {
    if (!std::exchange(::held, true)) BATON::wait(::desk.free);
    return ::landed();
  }
  Take take = {.path = wanted.path, .lanes = {}};
  PEAKS::Level level;
  ::filled(take, level);
  ::brought(take, level);
}

auto SOUND::TIMELINE::READING::read() -> Whole { return ::count; }

auto SOUND::TIMELINE::READING::named() -> String {
  const String &path = ::desk.take.path;
  const Flag waited = std::ranges::any_of(
    INVENTORY::held().stocks,
    [&](const Stock &one) { return one.take.unread && one.take.path == path; });
  if (!::running || !waited) return {};
  return std::filesystem::path(path).filename().string();
}

void SOUND::TIMELINE::READING::close() {
  if (!::desk.worker.joinable()) return;
  ::desk.halt.store(true);
  if (::running && !std::exchange(::held, true)) BATON::wait(::desk.free);
  ::running = false;
  ::desk.worker.request_stop();
  ::desk.asked.release();
  ::desk.worker.join();
  ::desk.worker = {};
  ::desk.halt.store(false);
  ::desk.take = {};
  ::desk.level = {};
}
