// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.cycle.hpp"
#include "views.flags.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot INK = "tagword";
constexpr STRING::Hot CELL = "field";
constexpr Float ABOVE = 3.0f;
constexpr Float ORIGIN = 0.0f;

auto named(const String &stem) -> String { return stem + "." + VIEWS::LABEL; }

}  // namespace

void SOUND::VIEWS::field(const String &cloth, const String &stem) {
  const GUI::Handle page = document();
  const String id = ::named(stem);
  GUI::NODES::create(page, cloth.c_str(), ::CELL, id.c_str());
  GUI::set(page, id.c_str(), GUI::Style{::INK});
  GUI::set(page, id.c_str(), GUI::Depth{::ABOVE});
  GUI::set(page, id.c_str(), GUI::Size{LETTERED});
  GUI::set(page, id.c_str(), GUI::Position{::ORIGIN, ::ORIGIN});
  GUI::set(page, id.c_str(), GUI::Visibility{false});
}

void SOUND::VIEWS::unfield(const String &stem) {
  GUI::NODES::remove(document(), ::named(stem).c_str());
}

void SOUND::VIEWS::fielded(
  const String &cloth, const String &stem, const String &text, Float letter) {
  const GUI::Handle page = document();
  const String id = ::named(stem), name = cloth + "." + NAMED;
  GUI::set(page, id.c_str(), GUI::Size{letter});
  GUI::set(page, name.c_str(), GUI::Size{letter});
  const Flag editing = String(GUI::GET::editing(page)) == id;
  GUI::set(page, id.c_str(), GUI::Visibility{editing});
  GUI::set(page, id.c_str(), GUI::GET::extent(page, cloth.c_str()));
  if (!editing) GUI::set(page, id.c_str(), GUI::Text{text});
  GUI::set(page, name.c_str(), GUI::Text{text});
}
