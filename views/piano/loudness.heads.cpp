// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "piano.loudness.hpp"
#include "piano.pips.hpp"
#include "piano.weights.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace LOUDNESS = SOUND::VIEWS::ROLL::LOUDNESS;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;

constexpr STRING::Hot KIND = "panel";
constexpr STRING::Hot ROUND = "velocityhead";
constexpr STRING::Hot NOTE = "note";
constexpr STRING::Hot CHOSEN = "velocitychosen";
constexpr Float LEVEL = 0.0f;

struct Worn {
  Whole tier = NONE;
  Flag chosen = false;
  Float wide = 0.0f;
  auto operator==(const Worn &) const -> Bool = default;
};

VIEWS::Sided<VIEWS::Pool> pool;
VIEWS::Sided<Vector<Worn>> worn;

auto named(Whole at) -> String {
  return GUI::SAC::SEAT::named(LOUDNESS::HEADS, at);
}

void built(GUI::Handle page, Whole count) {
  BOARDS::sweep(page, LOUDNESS::HEADS, count, ::pool().stood);
  for (Whole at = ::pool().stood; at < count; ++at) {
    BOARDS::place(page, LOUDNESS::STRIP, ::KIND, ::named(at), {}, {});
    GUI::set(page, ::named(at).c_str(), GUI::Style{::ROUND});
  }
  VIEWS::built(::pool(), count);
  ::worn().resize(count);
}

void dressed(GUI::Handle page, Whole at, const Worn &now) {
  const Worn was = ::worn()[at];
  if (was == now) return;
  const String id = ::named(at);
  if (was.wide != now.wide)
    GUI::set(page, id.c_str(), GUI::Extent{now.wide, LOUDNESS::HEAD});
  ::worn()[at] = now;
  if (was.tier == now.tier && was.chosen == now.chosen) return;
  const String tint = ROLL::tinted(::NOTE, now.tier);
  GUI::set(page, id.c_str(), GUI::Style{now.chosen ? ::CHOSEN : tint.c_str()});
  if (!now.chosen) GUI::set(page, id.c_str(), GUI::Depth{::LEVEL});
}

void placed(GUI::Handle page, Whole at, const LOUDNESS::Stem &stem) {
  const Float hair = WEIGHTS::drawn(WEIGHTS::Face{LOUDNESS::HAIR});
  const Float wide = LOUDNESS::boarded(page, LOUDNESS::HEAD);
  const Float across = stem.across + (hair - wide) * ROLL::HALF;
  const Float down =
    LOUDNESS::deep() - LOUDNESS::height(stem) - LOUDNESS::HEAD * ROLL::HALF;
  GUI::set(page, ::named(at).c_str(), GUI::Position{across, down});
}

}  // namespace

void SOUND::VIEWS::ROLL::LOUDNESS::crown(
  GUI::Handle page, const Vector<Stem> &stems, Whole seats) {
  if (VIEWS::reborn(::pool())) ::worn().clear();
  if (seats != ::pool().stood) ::built(page, seats);
  VIEWS::light(::pool(), ::named, stems.size());
  const Vector<Whole> chosen = LOUDNESS::edited(page);
  const Vector<Pip> &plates = ROLL::plates();
  const Float wide = boarded(page, HEAD);
  for (Whole at = 0; at < stems.size(); ++at) {
    const Flag picked =
      std::ranges::find(chosen, stems[at].row) != chosen.end();
    ::dressed(page, at, {tier(plates[stems[at].row]), picked, wide});
    ::placed(page, at, stems[at]);
  }
}
