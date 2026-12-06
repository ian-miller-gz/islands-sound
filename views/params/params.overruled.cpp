// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../control.hpp"
#include "params.overruled.hpp"

namespace {
using namespace SOUND;

struct Worn {
  auto (*worn)(const VIEWS::RACK::Row &row) -> Flag = nullptr;
  STRING::Hot style = nullptr;
};

constexpr STRING::Hot KNOB = "knob";
constexpr STRING::Hot HEARING = "hearing";
constexpr STRING::Hot SCRIPTED = "scripted";
constexpr STRING::Hot OVERRULED = "overruled";

auto held(const VIEWS::RACK::Row &row) -> Flag {
  return CONTROL::SCRIPT::holding(VIEWS::RACK::addressed(row));
}

auto overridden(const VIEWS::RACK::Row &row) -> Flag {
  return CONTROL::overridden(VIEWS::RACK::addressed(row));
}

auto plain(const VIEWS::RACK::Row &) -> Flag { return true; }

constexpr Worn WORN[] = {
  {.worn = VIEWS::RACK::listening, .style = ::HEARING},
  {.worn = ::held, .style = ::SCRIPTED},
  {.worn = ::overridden, .style = ::OVERRULED},
  {.worn = ::plain, .style = ::KNOB}};

auto thrown(const VIEWS::RACK::Row &row) -> STRING::Hot {
  return VIEWS::RIG::thrown(
    VIEWS::RACK::described(row), VIEWS::RACK::held(row));
}

auto worn(const VIEWS::RACK::Row &row) -> STRING::Hot {
  const STRING::Hot style = std::ranges::find_if(
                              ::WORN,
                              [&](const Worn &table) { return table.worn(row); })
                              ->style;
  const STRING::Hot thrown = ::thrown(row);
  if (thrown == nullptr) return style;
  return style == ::KNOB || String(thrown) == VIEWS::RIG::LIT ? thrown : style;
}

}  // namespace

void SOUND::VIEWS::RACK::overruled(
  GUI::Handle page, const String &cell, const Row &row) {
  const Address address = addressed(row);
  const Flag overridden = CONTROL::overridden(address);
  const String dial = cell + "." + DIALLED;
  const String door = cell + "." + RIG::RESTORED;
  GUI::set(page, dial.c_str(), GUI::Style{::worn(row)});
  GUI::set(page, door.c_str(), GUI::Visibility{overridden});
  if (overridden && GUI::GET::clicked(page, door.c_str()))
    CONTROL::restore(address);
}

void SOUND::VIEWS::RACK::overruled(SHELL::Session &session) {
  for (const Address &address : CONTROL::overrides())
    session.print(
      std::format("overruled {} {}", address.node, address.parameter));
}
