// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "views.letters.hpp"

namespace {
constexpr STRING::Hot CUT = "…";
constexpr Whole MARKED = 1;
constexpr Float SIDES = 2.0f;
}  // namespace

auto SOUND::VIEWS::LETTERS::cropped(
  const String &text, Float wide, Float letter) -> String {
  const Whole columns = Whole(wide / (ADVANCE * letter));
  if (UNICODE::columns(text) <= columns) return text;
  if (columns <= ::MARKED) return {};
  String cut;
  Whole at = 0;
  while (UNICODE::columns(cut) + ::MARKED < columns)
    cut += UNICODE::encode(UNICODE::decode(text, at));
  return cut + String(::CUT);
}

auto SOUND::VIEWS::LETTERS::run(GUI::Handle page, STRING::Hot id) -> Float {
  return GUI::GET::measured(page, id).w - ::SIDES * GUI::GET::pad(page, id);
}

auto SOUND::VIEWS::LETTERS::fits(
  GUI::Handle page, STRING::Hot id, const String &whole) -> Flag {
  return cropped(whole, run(page, id), GUI::GET::size(page, id)) == whole;
}

auto SOUND::VIEWS::LETTERS::fit(
  GUI::Handle page, STRING::Hot id, const String &whole) -> String {
  const String text = cropped(whole, run(page, id), GUI::GET::size(page, id));
  if (GUI::GET::text(page, id) != text) GUI::set(page, id, GUI::Text{text});
  GUI::TIP::note(page, id, text == whole ? String() : whole);
  return text;
}
