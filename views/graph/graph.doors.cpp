// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../graph.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PALETTE = "graph.palette";
constexpr STRING::Hot DOOR = "graph.palette.door";
constexpr STRING::Hot PLUS = "graph.plus";
constexpr STRING::Hot GRIP = "graph.handle";
constexpr STRING::Hot REGION = "graph";
constexpr STRING::Hot WORN = "place";
constexpr Float LETTER = 14.0f;
constexpr Float PAD = 8.0f;
constexpr Float WEST = 8.0f;
constexpr Float APART = 6.0f;
constexpr Float NORTH = 3.0f;
constexpr Float TALL = 24.0f;
constexpr Float BAND = 30.0f;
constexpr Float SQUARE = 24.0f;

Map<GUI::Handle, Whole> stood;
Map<GUI::Handle, Whole> born;

auto named(Whole at) -> String { return std::format("{}.{}", ::DOOR, at); }

auto wide(const String &word) -> Float {
  return ::PAD * 2.0f + VIEWS::LETTERS::ADVANCE * ::LETTER * Float(word.size());
}

void build(Whole count) {
  const GUI::Handle page = VIEWS::document();
  for (Whole at = count; at < ::stood[page]; ++at)
    GUI::NODES::remove(page, ::named(at).c_str());
  for (Whole at = ::stood[page]; at < count; ++at) {
    const String id = ::named(at);
    GUI::NODES::create(page, ::PALETTE, "button", id.c_str());
    GUI::set(page, id.c_str(), GUI::Style{::WORN});
    GUI::set(page, id.c_str(), GUI::Size{::LETTER});
  }
  ::stood[page] = count;
}

auto room(GUI::Handle page) -> Float {
  const Float east = GUI::GET::origin(page, ::GRIP).x +
                     GUI::GET::extent(page, ::GRIP).w;
  return east - GUI::GET::origin(page, ::REGION).x - ::WEST;
}

void wrap(GUI::Position &at, Float run, Float room) {
  if (at.x <= ::WEST || at.x + run + ::PAD <= room) return;
  at = {::WEST, at.y + ::TALL + ::APART};
}

void pressed(const VIEWS::WIRED::PALETTE::Door &door) {
  using namespace SOUND::VIEWS::WIRED;
  if (browsing() && filed() == door.filing) return raise(false);
  raise(door.filing);
}

}  // namespace

void SOUND::VIEWS::WIRED::doors() {
  const GUI::Handle page = VIEWS::document();
  const Vector<PALETTE::Door> rows = PALETTE::doors();
  if (VIEWS::reborn(::born[page])) ::stood[page] = 0;
  if (rows.size() != ::stood[page]) ::build(rows.size());
  const Float room = ::room(page);
  GUI::Position at{::WEST, ::NORTH};
  Float widest = 0.0f;
  for (Whole door = 0; door < rows.size(); ++door) {
    const String id = ::named(door);
    const Float run = ::wide(rows[door].word);
    ::wrap(at, run, room);
    GUI::set(page, id.c_str(), at);
    GUI::set(page, id.c_str(), GUI::Extent{run, ::TALL});
    GUI::set(page, id.c_str(), GUI::Text{rows[door].word});
    if (GUI::GET::clicked(page, id.c_str())) ::pressed(rows[door]);
    at.x += run + ::APART;
    widest = std::max(widest, at.x);
  }
  ::wrap(at, ::SQUARE, room);
  GUI::set(page, ::PLUS, at);
  widest = std::max(widest, at.x + ::SQUARE + ::PAD);
  GUI::set(page, ::PALETTE, GUI::Extent{widest, at.y - ::NORTH + ::BAND});
}
