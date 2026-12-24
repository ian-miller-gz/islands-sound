// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../kind.hpp"
#include "piano.heads.hpp"
#include "piano.modes.hpp"
#include "piano.pips.hpp"
#include "piano.staff.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace HEADS = SOUND::VIEWS::ROLL::HEADS;

constexpr STRING::Hot INKS[] = {"staffhead", "staffchosen", "staffloose"};
static_assert(SOUND::KIND::named(INKS));

auto inked(const HEADS::Worn &now) -> String {
  if (now.ink != HEADS::RESTING) return ::INKS[now.ink];
  return ROLL::tinted(::INKS[now.ink], now.tier);
}

void show(GUI::Handle page, Whole row, const HEADS::Child &child, Flag shown) {
  const String id = HEADS::named(row, child);
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
  GUI::set(page, id.c_str(), shown ? child.size : GUI::Extent{});
}

void paint(GUI::Handle page, Whole row, const HEADS::Worn &now) {
  const String ink = ::inked(now);
  for (const HEADS::Child *child :
       {&HEADS::HEAD, &HEADS::MARK, &HEADS::ACCENT, &HEADS::GHOST})
    GUI::set(page, HEADS::named(row, *child).c_str(), GUI::Style{ink.c_str()});
}

}  // namespace

void SOUND::VIEWS::ROLL::HEADS::dress(
  GUI::Handle page, Whole row, const Worn &now) {
  const Flag struck = now.notation == ROLL::PERCUSSION;
  const STRING::Hot sign = ROLL::marked(now.pitch);
  const Integer place =
    now.place == ROLL::STAFF::NOWHERE ? ROLL::STAFF::top() : now.place;
  const String mark = named(row, MARK);
  GUI::set(page, named(row, HEAD).c_str(), GUI::Text{ROLL::headed(now.pitch)});
  GUI::set(page, mark.c_str(), GUI::Text{sign});
  GUI::set(
    page, mark.c_str(),
    GUI::Position{
      MARK.at.x, MARK.at.y - Float(place - ROLL::STAFF::top()) * ROLL::STEP});
  ::show(page, row, HEAD, struck);
  ::show(page, row, MARK, struck && !String(sign).empty());
  if (struck) ::paint(page, row, now);
  stressed(page, row, now);
}
