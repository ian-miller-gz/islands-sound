// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <threads.hpp>

#include "timeline.derive.hpp"
#include "timeline.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::TIMELINE::DERIVE;

struct Desk {
  Recipe key;
  Take take;
  Entry answer;
  THREADS::Signal asked{THREADS::EMPTY};
  THREADS::Signal free{THREADS::READY};
  THREADS::Shared<Flag> halted{false};
  THREADS::Worker worker;
};

Desk desk;
Flag held = false, running = false;
Vector<Recipe> queue;
Whole depth = 0, count = 0;

void run(THREADS::Token token) {
  while (true) {
    ::desk.asked.acquire();
    if (token.stop_requested()) return;
    ::desk.answer = make(::desk.key, ::desk.take, &::desk.halted);
    ::desk.free.release();
  }
}

auto idle() -> Flag {
  if (!::held) ::held = ::desk.free.try_acquire();
  return ::held;
}

void landed() {
  Entry entry = std::exchange(::desk.answer, Entry{});
  ::desk.take = {};
  ::running = false;
  if (::desk.halted.exchange(false)) return want(entry.key);
  ++::count;
  if (!wanted(entry.key)) return;
  const Whole stock = entry.key.stock;
  std::erase_if(entries(), [&](const Entry &one) {
    return one.key == entry.key || !wanted(one.key);
  });
  entries().push_back(std::move(entry));
  INVENTORY::derived(stock);
}

void posted() {
  while (!::queue.empty() && !wanted(::queue.front()))
    ::queue.erase(::queue.begin());
  if (::queue.empty() || !::idle()) return;
  ::desk.key = ::queue.front();
  ::queue.erase(::queue.begin());
  ::desk.take = INVENTORY::held().stocks[::desk.key.stock].take;
  if (!::desk.worker.joinable()) ::desk.worker = THREADS::Worker(::run);
  ::held = false;
  ::running = true;
  ::desk.asked.release();
}

}  // namespace

SOUND::TIMELINE::DERIVE::Deferred::Deferred() { ++::depth; }
SOUND::TIMELINE::DERIVE::Deferred::~Deferred() { --::depth; }

SOUND::TIMELINE::DERIVE::Waited::Waited() : depth(std::exchange(::depth, 0)) {}
SOUND::TIMELINE::DERIVE::Waited::~Waited() { ::depth = depth; }

auto SOUND::TIMELINE::DERIVE::deferred() -> Flag { return ::depth != 0; }

void SOUND::TIMELINE::DERIVE::want(const Recipe &key) {
  if (::running && ::desk.key == key) return;
  if (std::ranges::find(::queue, key) == ::queue.end()) ::queue.push_back(key);
}

void SOUND::TIMELINE::DERIVE::tend() {
  if (::running && !wanted(::desk.key)) ::desk.halted.store(true);
  if (::running && ::idle()) ::landed();
  if (!::running) ::posted();
}

auto SOUND::TIMELINE::DERIVE::pending() -> Whole {
  return ::queue.size() + (::running ? 1 : 0);
}

auto SOUND::TIMELINE::DERIVE::pending(Whole stock) -> Flag {
  if (::running && ::desk.key.stock == stock) return true;
  return std::ranges::any_of(
    ::queue, [stock](const Recipe &one) { return one.stock == stock; });
}

auto SOUND::TIMELINE::DERIVE::made() -> Whole { return ::count; }

void SOUND::TIMELINE::DERIVE::close() {
  ::queue.clear();
  if (!::desk.worker.joinable()) return;
  ::desk.halted.store(true);
  if (!::held) ::desk.free.acquire();
  ::held = true;
  ::running = false;
  ::desk.worker.request_stop();
  ::desk.asked.release();
  ::desk.worker.join();
  ::desk.worker = {};
  ::desk.answer = {};
  ::desk.take = {};
  ::desk.free.release();
  ::desk.halted.store(false);
  ::held = false;
  entries().clear();
}
