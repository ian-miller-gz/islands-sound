// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <limits>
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

auto bare(Whole stock) -> Flag;

auto wanted(const Recipe &key) -> Flag;

auto entries() -> Vector<Entry> &;

void want(const Recipe &key);

void ahead(Whole edits);

void ordered(Vector<Recipe> &keys, Whole head);

struct Wait {
  Flag passed = true;
  Whole frames = std::numeric_limits<Whole>::max();
  auto operator<=>(const Wait &) const = default;
};

auto waited(const ARRANGEMENT::TRACK::LANE::Clip &clip, Whole head) -> Wait;

auto awaited(const Recipe &key) -> Flag;
auto awaited(Whole stock) -> Flag;

void joined(const Recipe &key);

}  // namespace SOUND::TIMELINE::DERIVE
