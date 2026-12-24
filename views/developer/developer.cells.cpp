// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>
#include <cmath>
#include <format>

#include "developer.panel.hpp"

namespace {
using namespace SOUND;

constexpr Float REACH = 100.0f, TENTHS = 10.0f;
constexpr Char ZERO = '0', POINT = '.';

auto typing(GUI::Handle panel, const String &id) -> Flag {
  return GUI::GET::seated(panel) && String(GUI::GET::editing(panel)) == id;
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::number(Float value) -> String {
  String run = std::format("{:.3f}", value);
  run.erase(run.find_last_not_of(::ZERO) + 1);
  if (run.back() == ::POINT) run.pop_back();
  return run == "-0" ? "0" : run;
}

auto SOUND::VIEWS::DEVELOPER::number(const String &run, Float &value) -> Flag {
  const char *end = run.data() + run.size();
  const auto [last, fault] = std::from_chars(run.data(), end, value);
  return fault == std::errc() && last == end && std::isfinite(value);
}

auto SOUND::VIEWS::DEVELOPER::PANEL::typed(const String &id, String &run)
  -> Flag {
  const GUI::Handle panel = DEVELOPER::panel();
  const Flag edited = GUI::GET::edited(panel, id.c_str());
  const Flag committed = GUI::GET::committed(panel, id.c_str());
  run = GUI::GET::text(panel, id.c_str());
  if (committed) GUI::edit(panel, "");
  return edited || committed;
}

void SOUND::VIEWS::DEVELOPER::PANEL::write(
  const String &id, const String &run) {
  const GUI::Handle panel = DEVELOPER::panel();
  if (!::typing(panel, id)) GUI::set(panel, id.c_str(), GUI::Text{run});
}

auto SOUND::VIEWS::DEVELOPER::PANEL::dragged(
  const String &id, const String &shown, Float &value) -> Flag {
  const GUI::Handle panel = DEVELOPER::panel();
  const STRING::Hot cell = id.c_str();
  if (GUI::GET::dialled(panel, cell)) {
    value = std::round(GUI::GET::value(panel, cell) * ::TENTHS) / ::TENTHS;
    return true;
  }
  Float at = 0.0f;
  if (GUI::GET::held(panel) || !number(shown, at)) return false;
  GUI::set(
    panel, cell,
    GUI::Dial{.least = at - ::REACH, .most = at + ::REACH, .resting = at});
  GUI::set(panel, cell, GUI::Value{at});
  return false;
}
