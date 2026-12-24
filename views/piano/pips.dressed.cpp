// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "piano.modes.hpp"
#include "piano.pips.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NOTE = "note";
constexpr STRING::Hot LOOSE = "loose";
constexpr STRING::Hot HIT = "hit";
constexpr STRING::Hot STYLES[][2] = {{::NOTE, ::LOOSE}, {::HIT, ::HIT}};

constexpr STRING::Hot CHOSEN = "chosennote";

VIEWS::Sided<Whole> worn = {{NONE, NONE}};
VIEWS::Sided<Vector<Whole>> tiers;
VIEWS::Sided<Vector<Flag>> marks;

auto loosely(const VIEWS::ROLL::Pip &pip) -> Flag { return pip.stock == NONE; }

auto styled(Whole staffed, Flag loose, Whole tier) -> String {
  const STRING::Hot stem = ::STYLES[staffed][loose];
  if (staffed != 0 || loose) return stem;
  return VIEWS::ROLL::tinted(stem, tier);
}

}  // namespace

auto SOUND::VIEWS::ROLL::chosen(const Vector<Pip> &pips) -> Vector<Pip> {
  Vector<Pip> held;
  for (Whole row = 0; row < pips.size() && row < ::marks().size(); ++row)
    if (::marks()[row]) held.push_back(pips[row]);
  return held;
}

void SOUND::VIEWS::ROLL::dressed(
  GUI::Handle page, const Vector<Pip> &wanted, const Vector<Pip> &shown,
  const Vector<Whole> &rows) {
  const String stem = board();
  const Whole notation = GET::staffed() ? 1 : 0;
  const Flag again = notation != ::worn();
  ::worn() = notation;
  ::tiers().resize(wanted.size(), NONE);
  ::marks().resize(wanted.size(), false);
  for (const Whole row : rows) {
    const String id = GUI::SAC::SEAT::named(stem.c_str(), row);
    const Flag loose = ::loosely(wanted[row]);
    const Whole now = tier(wanted[row]);
    const Flag chosen = !loose && GUI::NGA::GET::selected(page, id.c_str());
    const Flag kept = row < shown.size() && ::loosely(shown[row]) == loose &&
                      ::tiers()[row] == now && ::marks()[row] == chosen;
    ::tiers()[row] = now;
    ::marks()[row] = chosen;
    if (!again && kept) continue;
    const String style = ::styled(notation, loose, now);
    GUI::set(page, id.c_str(), GUI::Style{style.c_str()});
    if (chosen && notation == 0)
      GUI::set(page, id.c_str(), GUI::Style{::CHOSEN});
    GUI::set(page, id.c_str(), GUI::Depth{loose ? LOOSE : SEATED});
  }
}
