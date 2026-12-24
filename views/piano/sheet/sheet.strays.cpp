// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/seat.hpp>
#include <map>

#include "../piano.easel.hpp"
#include "../piano.heads.hpp"
#include "../piano.loose.hpp"
#include "sheet.ink.hpp"
#include "sheet.page.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Float DEEP = 0.3f;

auto centred(const ROLL::Pip &pip, GUI::Position corner) -> GUI::Position {
  const Float half = ROLL::HALF * ROLL::SPACE * SYSTEMS::placed(pip.at).size;
  return {corner.x + half, corner.y + half};
}

auto plated(const ROLL::Pip &pip, Whole row) -> GUI::Position {
  const String id = GUI::SAC::SEAT::named(ROLL::board().c_str(), row);
  return ::centred(pip, GUI::GET::position(VIEWS::document(), id.c_str()));
}

void pulled(INK::Page &page, const ROLL::Pip &pip) {
  const Float deep = ::DEEP * ROLL::SPACE;
  const SYSTEMS::Place at = SYSTEMS::placed(pip.at);
  const GUI::Position head = ::centred(pip, ROLL::boxed(pip).at);
  const Float lane = (head.y - at.y) / at.size - ROLL::HALF * deep;
  for (const SYSTEMS::Piece &one : SYSTEMS::cut(pip.at, pip.at + pip.length)) {
    const SYSTEMS::System &row = SYSTEMS::GET::systems()[one.system];
    const Float from = one.system == at.system ? at.x : one.from;
    page.blocks.push_back(
      {from, row.top + lane * row.size, one.to - from, deep * row.size,
       INK::CHOSEN});
  }
}

using Written = std::map<std::pair<Whole, Whole>, Whole>;

auto written() -> Written {
  Written lengths;
  if (!SHEET::GET::sheet().stale) return lengths;
  for (const SHEET::Sound &one : SHEET::GET::sheet().source.sounds)
    if (one.row != NONE) lengths.insert({{one.at, one.pitch}, one.length});
  return lengths;
}

void stale(
  INK::Page &page, const ROLL::Pip &pip, GUI::Position at,
  const Written &lengths) {
  const auto sound = lengths.find({pip.at, pip.pitch});
  if (sound == lengths.end()) return SHEET::floated(page, pip, at, INK::NOTE);
  if (sound->second != pip.length) ::pulled(page, pip);
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::strays() -> INK::Page {
  INK::Page page;
  const Vector<Whole> lifted = worn().lifted;
  const Vector<Pip> &drawn = plates();
  const Flag stale = GET::sheet().stale;
  const ::Written lengths = ::written();
  const Flag still = !stale && lifted.empty() && loose().empty();
  for (Whole row = 0; row < drawn.size() && !still; ++row) {
    const Flag carried = std::ranges::binary_search(lifted, row);
    if (!stale && !carried && drawn[row].stock != NONE) continue;
    const GUI::Position at = ::plated(drawn[row], row);
    if (carried)
      SHEET::floated(page, drawn[row], at, INK::CHOSEN);
    else if (drawn[row].stock == NONE)
      SHEET::floated(page, drawn[row], at, INK::FLOATING);
    else
      ::stale(page, drawn[row], at, lengths);
  }
  const Pip hint = EASEL::hinted();
  if (hint.length != 0)
    SHEET::floated(page, hint, ::centred(hint, boxed(hint).at), INK::ECHO);
  return page;
}
