// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../piano.hands.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

VIEWS::Sided<SHEET::Sheet> sheets;

auto held() -> Flag {
  if (!GUI::SAC::CARRY::GET::carried(VIEWS::document()).empty()) return true;
  return VIEWS::ROLL::HANDS::GET::stroke().standing;
}

auto noted(SHEET::Source &now, const SHEET::Source &stood) -> Flag {
  if (now.gathered == stood.gathered) return true;
  now.sounds = SHEET::gathered();
  return now.sounds == stood.sounds;
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::engrave() {
  Source source = sourced();
  Sheet &sheet = ::sheets();
  Source &stood = sheet.source;
  const Flag noted = ::noted(source, stood);
  if (sheet.made != 0 && roomed(source, stood)) {
    sheet.stale = !noted || !same(source, stood);
    if (noted) stood.gathered = source.gathered;
    if (::held() || !sheet.stale) return;
  }
  if (noted) source.sounds = std::move(stood.sounds);
  sheet = engraved(std::move(source));
}

auto SOUND::VIEWS::ROLL::SHEET::GET::seat(Whole row) -> const Seat * {
  const Sheet &held = sheet();
  if (held.stale || row >= held.seats.size()) return nullptr;
  return held.seats[row].stands ? &held.seats[row] : nullptr;
}

auto SOUND::VIEWS::ROLL::SHEET::GET::sheet() -> const Sheet & {
  if (::sheets().made == 0) engrave();
  return ::sheets();
}
