// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../lane/lane.mark.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot HEAD = "head";
constexpr STRING::Hot MARK = "lanemark";

VIEWS::Sided<Vector<String>> worn;
VIEWS::Sided<Whole> born;

auto marked(
  const VIEWS::ARRANGEMENT::Stand &stand, const VIEWS::LANE::Mark &mark)
  -> Flag {
  return stand.track == mark.track && stand.lane == mark.lane;
}

void wear(const String &id, const String &style, Flag framed) {
  const GUI::Handle page = VIEWS::document();
  GUI::set(page, id.c_str(), GUI::Style{style.c_str()});
  if (framed) GUI::set(page, id.c_str(), GUI::Style{::MARK});
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::dress(const Vector<Stand> &stands) {
  const LANE::Mark mark = LANE::lit() ? LANE::marked() : LANE::Mark{};
  if (VIEWS::reborn(::born()) || ::worn().size() != stands.size())
    ::worn().assign(stands.size(), String());
  for (Whole row = 0; row < stands.size(); ++row) {
    const Flag framed = ::marked(stands[row], mark);
    const String style = String(::HEAD) + stands[row].kind;
    const String wanted = framed ? style + ::MARK : style;
    if (::worn()[row] == wanted) continue;
    ::wear(ground(stands[row].id), style, framed);
    ::worn()[row] = wanted;
  }
}
