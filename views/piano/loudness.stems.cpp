// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "piano.loudness.hpp"
#include "piano.weights.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace LOUDNESS = SOUND::VIEWS::ROLL::LOUDNESS;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;

constexpr STRING::Hot KIND = "panel";
constexpr STRING::Hot DRESS[] = {"velocitystem", "staffchosen"};

VIEWS::Sided<VIEWS::Pool> pool;
VIEWS::Sided<Vector<Whole>> worn;
VIEWS::Sided<Vector<LOUDNESS::Stem>> shown;

auto named(Whole at) -> String {
  return GUI::SAC::SEAT::named(LOUDNESS::STEMS, at);
}

void built(GUI::Handle page, Whole count) {
  BOARDS::sweep(page, LOUDNESS::STEMS, count, ::pool().stood);
  for (Whole at = ::pool().stood; at < count; ++at)
    BOARDS::place(page, LOUDNESS::STRIP, ::KIND, ::named(at), {}, {});
  VIEWS::built(::pool(), count);
  ::worn().resize(count, NONE);
}

void dressed(GUI::Handle page, Whole at, Flag chosen) {
  const Whole now = Whole(chosen);
  if (::worn()[at] == now) return;
  GUI::set(page, ::named(at).c_str(), GUI::Style{::DRESS[now]});
  ::worn()[at] = now;
}

void placed(GUI::Handle page, Whole at, const LOUDNESS::Stem &stem) {
  const String id = ::named(at);
  const Float wide = WEIGHTS::drawn(WEIGHTS::Face{LOUDNESS::HAIR});
  const Float tall = LOUDNESS::height(stem);
  GUI::set(
    page, id.c_str(), GUI::Position{stem.across, LOUDNESS::deep() - tall});
  GUI::set(page, id.c_str(), GUI::Extent{wide, tall});
}

}  // namespace

auto SOUND::VIEWS::ROLL::LOUDNESS::gathered() -> Vector<Stem> {
  Vector<Stem> stems;
  const Vector<Pip> &plates = ROLL::plates();
  for (Whole row = 0; row < plates.size(); ++row) {
    const SYSTEMS::Place at = SYSTEMS::placed(plates[row].at);
    if (plates[row].stock == NONE || plates[row].index == NONE) continue;
    if (at.system == GET::system())
      stems.push_back({row, plates[row].stock, plates[row].index, at.x});
  }
  return stems;
}

void SOUND::VIEWS::ROLL::LOUDNESS::seat(
  GUI::Handle page, const Vector<Stem> &stems) {
  if (VIEWS::reborn(::pool())) ::worn().clear();
  const Whole seats =
    VIEWS::sized(::pool(), stems.size(), GUI::GET::measured(page, STRIP).w);
  if (seats != ::pool().stood) {
    crown(page, {}, 0);
    ::built(page, seats);
  }
  VIEWS::light(::pool(), ::named, stems.size());
  const Vector<Whole> chosen = LOUDNESS::edited(page);
  for (Whole at = 0; at < stems.size(); ++at) {
    ::dressed(
      page, at, std::ranges::find(chosen, stems[at].row) != chosen.end());
    ::placed(page, at, stems[at]);
  }
  crown(page, stems, seats);
  ::shown() = stems;
}

void SOUND::VIEWS::ROLL::LOUDNESS::bare(GUI::Handle page) {
  if (VIEWS::reborn(::pool())) ::worn().clear();
  crown(page, {}, 0);
  if (::pool().stood != 0) ::built(page, 0);
  ::shown().clear();
  value(page, {});
}

auto SOUND::VIEWS::ROLL::LOUDNESS::stems() -> const Vector<Stem> & {
  return ::shown();
}
