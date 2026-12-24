// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../cache.hpp"
#include "../stretch.hpp"
#include "timeline.derived.hpp"

namespace SOUND::TIMELINE::DERIVE {

using Tune = ARRANGEMENT::TRACK::LANE::Tune;

struct Recipe {
  Whole stock = NONE;
  Float ratio = 0.0f;
  Integer cents = 0;
  Vector<Tune> tunes;
  Whole stirred = NONE;
  auto operator==(const Recipe &other) const -> bool;
};

struct Entry {
  Recipe key;
  Take take;
  PEAKS::Level level;

  std::optional<CACHE::Key> fresh = {};
};

auto make(const Recipe &key, const Take &take, STRETCH::Halt halt = nullptr)
  -> Entry;

auto prepared(const Recipe &key, const Take &take, STRETCH::Halt halt) -> Entry;

auto keyed(Whole stock, const ARRANGEMENT::TRACK::LANE::Clip &clip) -> Recipe;
auto neutral(const ARRANGEMENT::TRACK::LANE::Clip &clip) -> Flag;
auto found(const Recipe &key) -> const Entry *;

auto wanted(const Recipe &key) -> Flag;

auto entries() -> Vector<Entry> &;

void want(const Recipe &key);

void ahead(Whole edits);

void ordered(Vector<Recipe> &keys, Whole head);

auto awaited(const Recipe &key) -> Flag;

void joined(const Recipe &key);

auto deferred() -> Flag;

}  // namespace SOUND::TIMELINE::DERIVE
