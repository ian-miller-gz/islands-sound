// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <format>
#include <iterator>
#include <ranges>

#include "../../text.hpp"
#include "trace.edit.hpp"

namespace {
using namespace SOUND;
namespace EDIT = SOUND::VIEWS::TRACE::EDIT;

constexpr STRING::Hot FORCE = "trace.edit.force";
constexpr STRING::Hot AMOUNT = "trace.edit.amount";
constexpr Whole LEAST = 1;

constexpr STRING::Hot MODES[] = {
  "menu.force.as-written", "menu.force.scaled", "menu.force.fixed"};
constexpr STRING::Hot UNITS[] = {"", "%", ""};

auto rows() -> Vector<String> {
  return TEXT::GET::strings(::MODES);
}

auto notes() -> Flag {
  const ARRANGEMENT::TRACK::Lane *lane = EDIT::held();
  return lane != nullptr && lane->kind == KIND::NOTES;
}

auto typed(GUI::Handle page, const Force &force) -> Whole {
  const String run = GUI::GET::text(page, ::AMOUNT);
  const Whole typed = std::strtoul(run.c_str(), nullptr, 10);
  if (typed == 0) return force.amount;
  return std::min(typed, Force::LIMITS[force.mode]);
}

auto seated(GUI::Handle page) -> Flag {
  return String(GUI::GET::editing(page)) == ::AMOUNT && GUI::GET::seated(page);
}

void shown(GUI::Handle page) {
  const Force &force = EDIT::sheet().force;
  const Flag notes = ::notes();
  GUI::set(
    page, ::FORCE,
    GUI::Text{notes ? TEXT::get(::MODES[force.mode]) : String()});
  const Flag amounted = notes && force.mode != Force::WRITTEN;
  GUI::set(page, ::AMOUNT, GUI::Visibility{amounted});
  if (!amounted) return void(GUI::set(page, ::AMOUNT, GUI::Text{""}));
  const Whole most = Force::LIMITS[force.mode];
  GUI::set(
    page, ::AMOUNT,
    GUI::Dial{
      Float(::LEAST), Float(most), Float(Force::FULL), most - ::LEAST,
      GUI::Dial::NONE});
  if (::seated(page)) return;
  GUI::set(page, ::AMOUNT, GUI::Value{Float(force.amount)});
  GUI::set(
    page, ::AMOUNT,
    GUI::Text{std::format("{}{}", force.amount, ::UNITS[force.mode])});
}

}  // namespace

void SOUND::VIEWS::TRACE::EDIT::forced(GUI::Handle page) {
  sheet().force = held()->force;
  ::shown(page);
}

auto SOUND::VIEWS::TRACE::EDIT::forcing(GUI::Handle page) -> Flag {
  Force &force = sheet().force;
  const Whole row = VIEWS::MENU::taken(::FORCE);
  if (row < std::size(::MODES) && row != force.mode) force = {.mode = row};
  if (GUI::GET::clicked(page, ::FORCE)) {
    VIEWS::MENU::raise(::rows(), ::FORCE, ::FORCE);
    VIEWS::MENU::tips(VIEWS::TOOLTIPS::filled(::MODES));
  }
  if (GUI::GET::dialled(page, ::AMOUNT))
    force.amount =
      static_cast<Whole>(std::lround(GUI::GET::value(page, ::AMOUNT)));
  if (GUI::GET::committed(page, ::AMOUNT)) force.amount = ::typed(page, force);
  ::shown(page);
  return row != NONE;
}
