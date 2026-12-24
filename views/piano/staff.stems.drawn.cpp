// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>
#include <utility>

#include "../../boards.hpp"
#include "piano.grid.hpp"
#include "piano.stems.hpp"
#include "piano.washes.hpp"
#include "piano.weights.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;

constexpr STRING::Hot UPRIGHT = "stem", INK = "staffstem", PANEL = "panel";
constexpr Float REACH = ROLL::HALF * ROLL::INK.wide * ROLL::EM;

VIEWS::Sided<VIEWS::Pool> pool;
struct Cut {
  Float wide = 0.0f, grain = 0.0f;
  auto operator==(const Cut &) const -> Bool = default;
};
VIEWS::Sided<Cut> worn;

auto named(Whole at) -> String {
  return std::format("{}.{}.{}", ROLL::board(), ::UPRIGHT, at);
}

void build(Whole count) {
  const GUI::Handle page = VIEWS::document();
  for (Whole at = count; at < ::pool().stood; ++at)
    BOARDS::drop(page, ::named(at));
  for (Whole at = ::pool().stood; at < count; ++at) {
    const String id = ::named(at);
    BOARDS::place(page, ROLL::board().c_str(), ::PANEL, id, {}, {});
    GUI::set(page, id.c_str(), GUI::Style{::INK});
    GUI::set(page, id.c_str(), GUI::Depth{ROLL::RULED});
  }
  VIEWS::built(::pool(), count);
}

void cut(const String &id, const STAFF::Stem &stem, Float wide) {
  const GUI::Handle page = VIEWS::document();
  const Float middle =
    ROLL::SYSTEMS::placed(stem.at).x + ROLL::HALF * ROLL::SPACE;
  const Float x = stem.foot ? middle - ::REACH : middle + ::REACH - wide;
  const Float head = STAFF::centred(stem.from);
  GUI::set(page, id.c_str(), GUI::Position{x, std::min(head, stem.tip)});
  GUI::set(page, id.c_str(), GUI::Extent{wide, std::abs(stem.tip - head)});
}

}  // namespace

void SOUND::VIEWS::ROLL::STAFF::upright(Flag moved) {
  const Flag fresh = VIEWS::reborn(::pool());
  const Cut now = {
    WEIGHTS::drawn(WEIGHTS::Across{WEIGHTS::STEM}), ROLL::grain()};
  const Flag same = std::exchange(::worn(), now) == now;
  if (!fresh && !moved && same) return;
  const Vector<Stem> &stems = GET::stems();
  ::build(VIEWS::sized(::pool(), stems.size(), window().w));
  VIEWS::light(::pool(), ::named, stems.size());
  for (Whole at = 0; at < stems.size(); ++at)
    ::cut(::named(at), stems[at], now.wide);
}

void SOUND::VIEWS::ROLL::STAFF::SHED::upright() {
  VIEWS::reborn(::pool());
  ::build(0);
}
