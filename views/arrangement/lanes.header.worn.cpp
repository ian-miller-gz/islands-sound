// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../lane/lane.mark.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot HEAD = "head";
constexpr STRING::Hot MARK = "lanemark";

VIEWS::Lasting<Vector<String>> worn;

auto marked(
  const VIEWS::ARRANGEMENT::Stand &stand,
  const Vector<VIEWS::LANE::Mark> &marks) -> Flag {
  return std::ranges::any_of(marks, [&](const VIEWS::LANE::Mark &mark) {
    return stand.track == mark.track && stand.lane == mark.lane;
  });
}

void wear(const String &id, const String &style, Flag framed) {
  const GUI::Handle page = VIEWS::document();
  GUI::set(page, id.c_str(), GUI::Style{style.c_str()});
  if (framed) GUI::set(page, id.c_str(), GUI::Style{::MARK});
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::dress(const Vector<Stand> &stands) {
  const Vector<LANE::Mark> marks =
    LANE::lit() ? LANE::selected() : Vector<LANE::Mark>();
  if (::worn.renewed() || ::worn().size() != stands.size())
    ::worn().assign(stands.size(), String());
  for (Whole row = 0; row < stands.size(); ++row) {
    const Flag framed = ::marked(stands[row], marks);
    const String style = String(::HEAD) + stands[row].kind;
    const String wanted = framed ? style + ::MARK : style;
    if (::worn()[row] == wanted) continue;
    ::wear(ground(stands[row].id), style, framed);
    ::worn()[row] = wanted;
  }
}
