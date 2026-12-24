// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../control.hpp"
#include "params.internal.hpp"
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

auto plain(const VIEWS::RACK::Row &) -> Flag { return true; }

constexpr Worn WORN[] = {
  {.worn = VIEWS::RACK::listening, .style = ::HEARING},
  {.worn = CONTROL::SCRIPT::holding, .style = ::SCRIPTED},
  {.worn = CONTROL::overridden, .style = ::OVERRULED},
  {.worn = ::plain, .style = ::KNOB}};

auto worn(const VIEWS::RACK::Row &row, const VIEWS::RACK::Standing &standing)
  -> STRING::Hot {
  const STRING::Hot style =
    std::ranges::find_if(::WORN, [&](const Worn &table) {
      return table.worn(row);
    })->style;
  const STRING::Hot thrown =
    VIEWS::RIG::thrown(standing.published, standing.value);
  if (thrown == nullptr) return style;
  return style == ::KNOB || String(thrown) == VIEWS::RIG::LIT ? thrown : style;
}

}  // namespace

auto SOUND::VIEWS::RACK::overruled(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing) -> Flag {
  const Flag overridden = CONTROL::overridden(row);
  const String dial = cell + "." + DIALLED;
  const String door = cell + "." + RIG::RESTORED;
  GUI::set(page, dial.c_str(), GUI::Style{::worn(row, standing)});
  GUI::set(page, door.c_str(), GUI::Visibility{overridden});
  if (!overridden || !GUI::GET::clicked(page, door.c_str())) return false;
  CONTROL::restore(row);
  return true;
}

void SOUND::VIEWS::RACK::overruled(SHELL::Session &session) {
  for (const Address &address : CONTROL::overrides())
    session.print(
      std::format("overruled {} {}", address.node, address.parameter));
}
