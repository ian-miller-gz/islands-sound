// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../baton.hpp"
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
  Baton free;
  THREADS::Shared<Flag> halted{false};
  THREADS::Worker worker;
};

Desk desk;
Flag held = false, running = false;
Vector<Recipe> queue;
Whole count = 0;

void run(THREADS::Token token) {
  while (true) {
    ::desk.asked.acquire();
    if (token.stop_requested()) return;
    ::desk.answer = prepared(::desk.key, ::desk.take, &::desk.halted);
    BATON::pass(::desk.free);
  }
}

auto idle() -> Flag { return ::held = ::held || BATON::taken(::desk.free); }

auto barring() -> Flag {
  return !awaited(::desk.key) &&
         std::ranges::any_of(::queue, [](const Recipe &key) {
           return awaited(key) && found(key) == nullptr;
         });
}

void landed() {
  Entry entry = std::exchange(::desk.answer, Entry{});
  ::desk.take = {};
  ::running = false;
  if (::desk.halted.exchange(false)) return want(entry.key);
  ++::count;
  if (entry.fresh.has_value()) CACHE::keep(*entry.fresh, entry.take.lanes);
  if (!wanted(entry.key)) return;
  const Whole stock = entry.key.stock;
  std::erase_if(entries(), [&](const Entry &one) {
    return one.key == entry.key || !wanted(one.key);
  });
  const Whole mark = entry.take.lanes.mark();
  entries().push_back(std::move(entry));
  INVENTORY::derived(stock, mark);
}

void posted(Whole head) {
  std::erase_if(::queue, [](const Recipe &key) {
    return found(key) != nullptr || !wanted(key);
  });
  if (::queue.empty() || !::idle()) return;
  ordered(::queue, head);
  ::desk.key = ::queue.front();
  ::queue.erase(::queue.begin());
  ::desk.take = INVENTORY::held().stocks[::desk.key.stock].take;
  if (!::desk.worker.joinable()) ::desk.worker = THREADS::Worker(::run);
  ::held = false;
  ::running = true;
  ::desk.asked.release();
}

}  // namespace

void SOUND::TIMELINE::DERIVE::want(const Recipe &key) {
  if (::running && ::desk.key == key) return;
  if (std::ranges::find(::queue, key) == ::queue.end()) ::queue.push_back(key);
}

void SOUND::TIMELINE::DERIVE::joined(const Recipe &key) {
  if (!::running || !(::desk.key == key) || ::desk.halted.load()) return;
  if (!::held) BATON::wait(::desk.free);
  ::held = true;
  ::landed();
}

void SOUND::TIMELINE::DERIVE::tend(Whole edits, Whole head) {
  if (::running && (!wanted(::desk.key) || ::barring()))
    ::desk.halted.store(true);
  if (::running && ::idle()) ::landed();
  ahead(edits);
  if (!::running) ::posted(head);
}

auto SOUND::TIMELINE::DERIVE::pending() -> Whole {
  return ::queue.size() + (::running ? 1 : 0);
}

auto SOUND::TIMELINE::DERIVE::made() -> Whole { return ::count; }

void SOUND::TIMELINE::DERIVE::close() {
  ::queue.clear();
  if (!::desk.worker.joinable()) return;
  ::desk.halted.store(true);
  if (!::held) BATON::wait(::desk.free);
  ::held = true;
  ::running = false;
  ::desk.worker.request_stop();
  ::desk.asked.release();
  ::desk.worker.join();
  ::desk.worker = {};
  ::desk.answer = {};
  ::desk.take = {};
  BATON::pass(::desk.free);
  ::desk.halted.store(false);
  ::held = false;
  entries().clear();
}
