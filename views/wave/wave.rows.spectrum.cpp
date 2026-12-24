// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <iterator>
#include <ranges>

#include "../../text.hpp"
#include "../lane/lane.face.hpp"
#include "wave.rows.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;
namespace LANE = SOUND::VIEWS::LANE;
namespace RIG = SOUND::VIEWS::RIG;

constexpr STRING::Hot NAME = "wave.rows.show";
constexpr STRING::Hot LABELS[] = {
  "menu.show.wave", "menu.show.spectrum", "menu.show.both"};
constexpr WAVE::Show SHOWS[] = {
  {.name = "wave", .peaks = true, .rms = true, .cells = false},
  {.name = "spectrum", .peaks = false, .rms = false, .cells = true},
  {.name = "both",
   .peaks = true,
   .rms = false,
   .cells = true,
   .ink = WAVE::BOTH}};
constexpr Whole STEPS = std::size(LABELS) - 1;
static_assert(std::size(SHOWS) == std::size(LABELS));

auto labels() -> Vector<String> { return TEXT::GET::strings(::LABELS); }

auto published() -> AUDIO::PLUGIN::Control {
  return {.steps = ::STEPS, .labels = ::labels(), .most = Float(::STEPS)};
}

auto chosen() -> Whole {
  return std::min(LANE::seen(WAVE::laned()).spectrum, ::STEPS);
}

auto fetched() -> Float { return Float(::chosen()); }

void stated(Float value) {
  LANE::faced(WAVE::laned()).spectrum = RIG::stepped(::published(), value);
}

}  // namespace

auto SOUND::VIEWS::WAVE::show() -> const Show& { return ::SHOWS[::chosen()]; }

auto SOUND::VIEWS::WAVE::SHOW::source() -> RIG::Source {
  return {
    .name = ::NAME,
    .published = ::published,
    .read = ::fetched,
    .write = ::stated};
}

void SOUND::VIEWS::WAVE::SHOW::door(GUI::Handle page, Whole row) {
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
