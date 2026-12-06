// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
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
};

auto make(const Recipe &key, const Take &take, STRETCH::Halt halt = nullptr)
  -> Entry;

auto wanted(const Recipe &key) -> Flag;

auto entries() -> Vector<Entry> &;

void want(const Recipe &key);

auto deferred() -> Flag;

}  // namespace SOUND::TIMELINE::DERIVE
