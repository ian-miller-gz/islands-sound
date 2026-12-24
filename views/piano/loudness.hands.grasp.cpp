// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <tuple>

#include <island/gui/nga.hpp>

#include "piano.loudness.hpp"
#include "piano.notes.hpp"
#include "piano.weights.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace LOUDNESS = SOUND::VIEWS::ROLL::LOUDNESS;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;

constexpr Float ORIGIN = 0.0f;
constexpr Float INSIDE = 1.0f;
constexpr Float GRASP = LOUDNESS::HEAD * ROLL::HALF + LOUDNESS::MARGIN;

}  // namespace

auto SOUND::VIEWS::ROLL::LOUDNESS::reach() -> Float { return deep() - HEAD; }

auto SOUND::VIEWS::ROLL::LOUDNESS::height(const Stem &stem) -> Float {
  return HEAD * HALF + velocity(stem) * reach();
}

auto SOUND::VIEWS::ROLL::LOUDNESS::boarded(GUI::Handle page, Float face)
  -> Float {
  const Float scale = GUI::NGA::GET::zoom(page, STRIP).value;
  return scale > ::ORIGIN ? face / scale : face;
}

auto SOUND::VIEWS::ROLL::LOUDNESS::grasped(
  GUI::Handle page, const Vector<Stem> &stems, Float x,
  Float y) -> const Stem * {
  const Vector<Whole> chosen = ROLL::chosen(page);
  const Float wide = boarded(page, ::GRASP);
  const Float hair = WEIGHTS::drawn(WEIGHTS::Face{HAIR}) * HALF;
  const auto apart = [&](const Stem &stem) {
    const Float across = std::abs(stem.across + hair - x) / wide;
    const Float down = std::abs(deep() - height(stem) - y) / ::GRASP;
    const Float far = std::max(across, down);
    const Flag loose = std::ranges::find(chosen, stem.row) == chosen.end();
    return std::tuple{far > ::INSIDE, loose, far};
  };
  const auto best = std::ranges::min_element(stems, {}, apart);
  if (best == stems.end() || std::get<0>(apart(*best))) return nullptr;
  return &*best;
}
