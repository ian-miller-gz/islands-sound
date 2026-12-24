// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <iterator>
#include <ranges>

#include "../../text.hpp"
#include "../lane/lane.face.hpp"
#include "wave.peaks.hpp"
#include "wave.rows.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;
namespace LANE = SOUND::VIEWS::LANE;
namespace RIG = SOUND::VIEWS::RIG;

constexpr STRING::Hot NAME = "wave.rows.level";
constexpr STRING::Hot LABELS[] = {"menu.level.linear", "menu.level.db"};
constexpr STRING::Hot READINGS[] = {"linear", "db"};
constexpr STRING::Hot LINE = "wave level {}";
constexpr Whole STEPS = std::size(LABELS) - 1;

auto labels() -> Vector<String> { return TEXT::GET::strings(::LABELS); }

auto published() -> AUDIO::PLUGIN::Control {
  return {.steps = ::STEPS, .labels = ::labels(), .most = Float(::STEPS)};
}

auto fetched() -> Float { return Float(WAVE::level()); }

void stated(Float value) {
  LANE::faced(WAVE::laned()).level = RIG::stepped(::published(), value);
}

}  // namespace

auto SOUND::VIEWS::WAVE::level() -> Whole {
  return std::min(LANE::seen(WAVE::laned()).level, ::STEPS);
}

void SOUND::VIEWS::WAVE::level(SHELL::Session &session) {
  session.print(std::format(::LINE, ::READINGS[level()]));
}

auto SOUND::VIEWS::WAVE::LEVEL::source() -> RIG::Source {
  return {
    .name = ::NAME,
    .published = ::published,
    .read = ::fetched,
    .write = ::stated,
    .choice = true};
}

void SOUND::VIEWS::WAVE::LEVEL::door(GUI::Handle page, Whole row) {
  const String cell = std::format("{}.{}", ROWS, row);
  const Whole taken = VIEWS::MENU::taken(cell.c_str());
  if (taken != NONE) ::stated(Float(taken));
  if (!GUI::GET::visibility(page, cell.c_str())) return;
  const String door = cell + "." + RIG::STEPPED;
  GUI::set(page, door.c_str(), GUI::Visibility{true});
  if (!RIG::asked(page, cell)) return;
  VIEWS::MENU::raise(::labels(), cell.c_str(), door.c_str());
  VIEWS::MENU::tips(VIEWS::TOOLTIPS::filled(::LABELS));
}
