// SPDX-License-Identifier: AGPL-3.0-or-later
#include <sstream>

#include "views.reborn.hpp"
#include "views.split.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PANEL = "panel";
constexpr STRING::Hot FIELD = "field";
constexpr STRING::Hot HIDDEN = "visible=false";
constexpr STRING::Hot RAISED[] = {"style=sheet", "style=menu"};
constexpr STRING::Hot DROPPED[] = {"tip", "menu", "params.choices", "choose"};

struct Kept {
  String id;
  Flag field = false;
  Flag shown = false;
  String text;
  GUI::Caret caret;
};

struct Seat {
  String id;
  Flag typing = false;
};

VIEWS::Sided<Vector<Kept>> held;
VIEWS::Sided<Seat> seats;

auto raised(const String &line, const String &kind, const String &id) -> Flag {
  if (kind != ::PANEL || line.find(::HIDDEN) == String::npos) return false;
  for (STRING::Hot dropped : ::DROPPED)
    if (id == dropped) return false;
  for (STRING::Hot style : ::RAISED)
    if (line.find(style) != String::npos) return true;
  return false;
}

auto authored() -> const Vector<Kept> & {
  static const Vector<Kept> kept = [] {
    const Vector<Byte> &bytes = VIEWS::SPLIT::layout();
    std::istringstream file(String(bytes.begin(), bytes.end()));
    Vector<Kept> found;
    for (String line; std::getline(file, line);) {
      std::istringstream tokens(line);
      String kind, id;
      if (!(tokens >> kind >> id)) continue;
      if (kind == ::FIELD || ::raised(line, kind, id))
        found.push_back({.id = id, .field = kind == ::FIELD});
    }
    return found;
  }();
  return kept;
}

}  // namespace

void SOUND::VIEWS::REBORN::kept(GUI::Handle page) {
  if (::held().empty()) ::held() = ::authored();
  for (Kept &one : ::held()) {
    if (!one.field) one.shown = GUI::GET::visibility(page, one.id.c_str());
    if (!one.field) continue;
    one.text = GUI::GET::text(page, one.id.c_str());
    one.caret = GUI::GET::caret(page, one.id.c_str());
  }
  ::seats() = {GUI::GET::editing(page), GUI::GET::seated(page)};
}

void SOUND::VIEWS::REBORN::laid(GUI::Handle page) {
  for (const Kept &one : ::held()) {
    if (!one.field && one.shown)
      GUI::set(page, one.id.c_str(), GUI::Visibility{true});
    if (one.field) GUI::set(page, one.id.c_str(), GUI::Text{one.text});
  }
  const Seat &seat = ::seats();
  if (!seat.id.empty()) GUI::edit(page, seat.id.c_str(), seat.typing);
  for (const Kept &one : ::held())
    if (one.field) GUI::set(page, one.id.c_str(), one.caret);
}
