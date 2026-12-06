// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "piano.loudness.hpp"
#include "piano.weights.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace LOUDNESS = SOUND::VIEWS::ROLL::LOUDNESS;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;

constexpr STRING::Hot KIND = "label";
constexpr STRING::Hot DRESS = "velocityvalue";
constexpr STRING::Hot LINE = "value {} stem {}";
constexpr Whole SEATS = 1;
constexpr Float WIDE = 24.0f;
constexpr Float RAISED = 2.0f;
constexpr Float ORIGIN = 0.0f;

VIEWS::Sided<VIEWS::Pool> pool;

auto named(Whole) -> String { return LOUDNESS::VALUE; }

void built(GUI::Handle page) {
  BOARDS::place(page, LOUDNESS::STRIP, ::KIND, LOUDNESS::VALUE, {}, {});
  GUI::set(page, LOUDNESS::VALUE, GUI::Style{::DRESS});
  GUI::set(page, LOUDNESS::VALUE, GUI::Depth{::RAISED});
  VIEWS::built(::pool(), ::SEATS);
}

auto found(const Vector<LOUDNESS::Stem> &stems) -> const LOUDNESS::Stem * {
  const Whole row = LOUDNESS::GET::turning();
  const auto at = std::ranges::find(stems, row, &LOUDNESS::Stem::row);
  return row == NONE || at == stems.end() ? nullptr : &*at;
}

auto east(GUI::Handle page) -> Float {
  const Float wide = GUI::GET::measured(page, LOUDNESS::STRIP).w;
  return GUI::NGA::GET::pan(page, LOUDNESS::STRIP).x +
         LOUDNESS::boarded(page, wide);
}

void seated(GUI::Handle page, const LOUDNESS::Stem &stem) {
  const Float hair = WEIGHTS::drawn(WEIGHTS::Face{LOUDNESS::HAIR});
  const Float head = LOUDNESS::boarded(page, LOUDNESS::HEAD);
  const Float gap = LOUDNESS::boarded(page, LOUDNESS::MARGIN);
  const Float wide = LOUDNESS::boarded(page, ::WIDE);
  const Float size = GUI::GET::style(page, ::DRESS).size;
  const Float west = stem.across + (hair - head) * ROLL::HALF;
  Float across = west + head + gap;
  if (across + wide > ::east(page)) across = west - gap - wide;
  const Float centre = LOUDNESS::deep() - LOUDNESS::height(stem);
  const Float down =
    std::clamp(centre - size * ROLL::HALF, ::ORIGIN, LOUDNESS::deep() - size);
  const Whole loud = LOUDNESS::loud(LOUDNESS::velocity(stem));
  GUI::set(page, LOUDNESS::VALUE, GUI::Position{across, down});
  GUI::set(page, LOUDNESS::VALUE, GUI::Extent{wide, size});
  GUI::set(page, LOUDNESS::VALUE, GUI::Size{LOUDNESS::boarded(page, size)});
  GUI::set(page, LOUDNESS::VALUE, GUI::Text{std::to_string(loud)});
}

}  // namespace

void SOUND::VIEWS::ROLL::LOUDNESS::value(
  GUI::Handle page, const Vector<Stem> &stems) {
  VIEWS::reborn(::pool());
  const Stem *stem = ::found(stems);
  if (stem != nullptr && ::pool().stood == 0) ::built(page);
  VIEWS::light(::pool(), ::named, Whole(stem != nullptr));
  if (stem != nullptr) ::seated(page, *stem);
}

void SOUND::VIEWS::ROLL::LOUDNESS::value(SHELL::Session &session) {
  const Vector<Stem> &shown = stems();
  const Stem *stem = ::found(shown);
  if (stem == nullptr) return;
  session.print(
    std::format(::LINE, loud(velocity(*stem)), Whole(stem - shown.data())));
}
