// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "../views.letters.hpp"
#include "graph.browse.called.hpp"
#include "graph.replace.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::BROWSE;

constexpr STRING::Hot CATALOG = HEAD;
constexpr STRING::Hot APART = " / ";
constexpr STRING::Hot CUT = "…";
constexpr STRING::Hot FRAME = "graph.browse.frame";
constexpr STRING::Hot SOUGHT = "graph.browse.sought";
constexpr Float WIDEST = 180.0f;
constexpr Float NARROWEST = 96.0f;
constexpr Float SHARE = 0.45f;
constexpr Float EDGE = 8.0f;
constexpr Float INSET = 6.0f;

void widen(GUI::Handle page, STRING::Hot id, Float wide) {
  GUI::set(page, id, GUI::Extent{wide, GUI::GET::extent(page, id).h});
}

void roomed(GUI::Handle page) {
  const Float whole = GUI::GET::measured(page, PANEL).w;
  const Float field = std::clamp(whole * ::SHARE, ::NARROWEST, ::WIDEST);
  ::widen(page, ::FRAME, field);
  ::widen(page, FIND, field);
  ::widen(page, ::SOUGHT, field - ::INSET);
  ::widen(page, HEAD, field + ::EDGE + ::EDGE);
}

auto parts(const String &filing) -> Vector<String> {
  Vector<String> names = {titled().empty() ? TEXT::get(::CATALOG) : titled()};
  for (String rest = filing; !rest.empty(); rest = up(rest)) {
    const Whole at = rest.rfind(WITHIN);
    names.insert(
      names.begin() + 1,
      called(
        at == String::npos ? rest : rest.substr(at + String(WITHIN).size())));
  }
  return names;
}

auto joined(const Vector<String> &names, Whole from) -> String {
  String said = from == 0 ? String() : String(::CUT);
  for (Whole at = from; at < names.size(); ++at)
    said += (said.empty() ? String() : String(::APART)) + names[at];
  return said;
}

}  // namespace

void SOUND::VIEWS::WIRED::BROWSE::head(GUI::Handle page, const String &filing) {
  ::roomed(page);
  const Vector<String> names = ::parts(filing);
  const String whole = ::joined(names, 0);
  Whole from = 0;
  while (from + 1 < names.size() &&
         !VIEWS::LETTERS::fits(page, HEAD, ::joined(names, from)))
    ++from;
  VIEWS::LETTERS::fit(page, HEAD, ::joined(names, from));
  if (from != 0) GUI::TIP::note(page, HEAD, whole);
  GUI::set(page, UP, GUI::Visibility{!filing.empty()});
}
