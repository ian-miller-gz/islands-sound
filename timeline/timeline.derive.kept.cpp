// SPDX-License-Identifier: AGPL-3.0-or-later
#include <bit>
#include <cmath>
#include <cstdint>
#include <numbers>

#include "../score.hpp"
#include "timeline.derive.hpp"
#include "timeline.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::TIMELINE::DERIVE;
using CACHE::Bits;
using CACHE::Key;

constexpr Whole TONE = 3 * STRETCH::WINDOW, CYCLE = 100;
const Recipe TRIAL = {
  .ratio = 1.25f,
  .cents = 300,
  .tunes = {{.at = TONE / 4, .frames = TONE / 4, .cents = -200}}};

auto folded(Key key, const Recipe &recipe) -> Key {
  key = CACHE::folded(key, std::bit_cast<std::uint32_t>(recipe.ratio));
  key = CACHE::folded(key, Bits(recipe.cents));
  for (const Tune &tune : recipe.tunes) {
    key = CACHE::folded(key, tune.at);
    key = CACHE::folded(key, tune.frames);
    key = CACHE::folded(key, Bits(tune.cents));
  }
  return CACHE::folded(key, recipe.tunes.size());
}

auto stretcher() -> Key {
  Vector<Float> tone(::TONE);
  for (Whole at = 0; at < tone.size(); ++at)
    tone[at] =
      std::sin(2.0f * std::numbers::pi_v<Float> * Float(at) / Float(::CYCLE));
  const Entry made = make(::TRIAL, {.path = {}, .lanes = Samples({tone})});
  return CACHE::folded(CACHE::digest(made.take.lanes), STRETCH::VERSION);
}

auto sounded(const Samples &lanes) -> Key {
  thread_local Whole mark = 0;
  thread_local Key key;
  if (lanes.mark() == mark && mark != 0) return key;
  mark = lanes.mark();
  return key = CACHE::digest(lanes);
}

auto told(const Recipe &recipe, const Take &take) -> Key {
  static const Key stretcher = ::stretcher();
  Key key = ::sounded(take.lanes);
  key = CACHE::folded(key, stretcher.high);
  key = CACHE::folded(key, stretcher.low);
  return ::folded(CACHE::folded(key, RATE), recipe);
}

}  // namespace

auto SOUND::TIMELINE::DERIVE::prepared(
  const Recipe &key, const Take &take, STRETCH::Halt halt) -> Entry {
  if (CACHE::GET::limit() == 0) return make(key, take, halt);
  const CACHE::Key sum = ::told(key, take);
  Entry entry = {.key = key, .take = take, .level = {}};
  if (CACHE::read(sum, entry.take.lanes)) {
    entry.level = PEAKS::level(entry.take);
    return entry;
  }
  entry = make(key, take, halt);
  entry.fresh = sum;
  return entry;
}
