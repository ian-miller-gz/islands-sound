// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../stretch.hpp"
#include "timeline.derive.hpp"
#include "timeline.internal.hpp"
#include "timeline.reading.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::TIMELINE::DERIVE;
using ARRANGEMENT::TRACK::LANE::Clip;

auto spans(const Vector<Tune> &tunes) -> Vector<STRETCH::Span> {
  Vector<STRETCH::Span> spans;
  for (const Tune &tune : tunes)
    spans.push_back(
      {.at = tune.at, .frames = tune.frames, .cents = tune.cents});
  return spans;
}

auto answered(Whole stock, const Clip &clip, Flag wait) -> TIMELINE::Derived {
  const Inventory &pool = INVENTORY::held();
  if (stock >= pool.stocks.size()) return {};
  if (pool.stocks[stock].take.unread) {
    if (!wait) return {.pending = true};
    TIMELINE::READING::need(stock);
  }
  if (neutral(clip) || bare(stock))
    return {&pool.stocks[stock].take, &PEAKS::GET::level(stock)};
  const Recipe key = keyed(stock, clip);
  if (const Entry *entry = found(key); entry != nullptr)
    return {&entry->take, &entry->level};
  if (!wait) {
    want(key);
    return {.pending = true};
  }
  joined(key);
  if (const Entry *entry = found(key); entry != nullptr)
    return {&entry->take, &entry->level};
  std::erase_if(entries(), [](const Entry &one) { return !wanted(one.key); });
  const Entry &entry =
    entries().emplace_back(make(key, pool.stocks[stock].take));
  return {&entry.take, &entry.level};
}

}  // namespace

auto SOUND::TIMELINE::DERIVE::make(
  const Recipe &key, const Take &take, STRETCH::Halt halt) -> Entry {
  Entry entry = {.key = key, .take = {}, .level = {}};
  entry.take = STRETCH::stretched(
    key.tunes.empty() ? take : STRETCH::spliced(take, ::spans(key.tunes), halt),
    key.ratio, key.cents, halt);
  if (halt == nullptr || !halt->load()) entry.level = PEAKS::level(entry.take);
  return entry;
}

auto SOUND::TIMELINE::derived(Whole stock, const Clip &clip) -> Derived {
  return ::answered(stock, clip, !DERIVE::deferred());
}

auto SOUND::TIMELINE::derive(Whole stock, const Clip &clip) -> Derived {
  return ::answered(stock, clip, true);
}
