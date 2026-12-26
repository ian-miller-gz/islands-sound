// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/tip.hpp>

#include "../../graph.hpp"
#include "../views.internal.hpp"
#include "graph.internal.hpp"
#include "graph.panel.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PALETTE = "graph.palette";
constexpr STRING::Hot DOOR = "graph.palette.door";
constexpr STRING::Hot PLUS = "graph.plus";
constexpr STRING::Hot LIT = "selected";
constexpr Float LETTER = 18.0f;
constexpr Float WEST = 8.0f;
constexpr Float APART = 4.0f;
constexpr Float NORTH = 3.0f;
constexpr Float TALL = 24.0f;
constexpr Float BAND = 30.0f;
constexpr Float SIDE = 28.0f;

Map<GUI::Handle, VIEWS::Pool> pools;

auto named(Whole at) -> String { return std::format("{}.{}", ::DOOR, at); }

auto raised(const VIEWS::WIRED::PALETTE::Door &door) -> Flag {
  return VIEWS::WIRED::browsing() && VIEWS::WIRED::filed() == door.filing;
}

void dressed(
  GUI::Handle page, const String &id, const VIEWS::WIRED::PALETTE::Door &door) {
  GUI::set(page, id.c_str(), GUI::Extent{::SIDE, ::TALL});
  GUI::set(page, id.c_str(), GUI::Text{door.face});
  GUI::set(page, id.c_str(), GUI::Style{::raised(door) ? ::LIT : VIEWS::PLAIN});
  GUI::TIP::note(page, id.c_str(), door.word);
}

void build(GUI::Handle page, Whole count) {
  for (Whole at = count; at < ::pools[page].stood; ++at)
    GUI::NODES::remove(page, ::named(at).c_str());
  for (Whole at = ::pools[page].stood; at < count; ++at) {
    const String id = ::named(at);
    GUI::NODES::create(page, ::PALETTE, "button", id.c_str());
    GUI::set(page, id.c_str(), GUI::Size{::LETTER});
  }
  VIEWS::built(::pools[page], count);
}

auto body(GUI::Handle page) -> Float {
  return GUI::GET::extent(page, VIEWS::TOOLS::PALETTE).w;
}

void wrap(GUI::Position &at, Float room) {
  if (at.x + ::SIDE <= room) return;
  at = {::WEST, at.y + ::TALL + ::APART};
}

void pressed(const VIEWS::WIRED::PALETTE::Door &door) {
  if (::raised(door)) return VIEWS::WIRED::raise(false);
  VIEWS::WIRED::raise(door.filing);
}

}  // namespace

void SOUND::VIEWS::WIRED::doors() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  const Vector<PALETTE::Door> rows = PALETTE::doors();
  VIEWS::reborn(::pools[page]);
  if (rows.size() != ::pools[page].stood) ::build(page, rows.size());
  const Float wide = ::body(page);
  const Float room = wide - ::WEST;
  GUI::Position at{::WEST, ::NORTH};
  for (Whole door = 0; door < rows.size(); ++door) {
    const String id = ::named(door);
    ::wrap(at, room);
    GUI::set(page, id.c_str(), at);
    ::dressed(page, id, rows[door]);
    if (GUI::GET::clicked(page, id.c_str())) ::pressed(rows[door]);
    at.x += ::SIDE + ::APART;
  }
  ::wrap(at, room);
  GUI::set(page, ::PLUS, at);
  GUI::set(page, ::PALETTE, GUI::Extent{wide, at.y - ::NORTH + ::BAND});
}
