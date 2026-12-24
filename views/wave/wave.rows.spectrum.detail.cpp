// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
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

enum : Whole { WINDOW, SCALE };
constexpr STRING::Hot SCALES[] = {
  "menu.scale.linear", "menu.scale.log", "menu.scale.mel"};
static_assert(std::size(SCALES) == std::size(SPECTRUM::SCALES));
constexpr STRING::Hot NAMES[] = {"wave.rows.window", "wave.rows.scale"};
constexpr STRING::Hot TIP = "menu.detail.hint";

struct Row {
  STRING::Hot name = "";
  auto (*labels)() -> Vector<String> = nullptr;
  Whole &(*field)(LANE::Face &) = nullptr;
  auto (*chosen)() -> Whole = nullptr;
  auto (*hints)() -> Vector<String> = nullptr;
};

auto sizes() -> Vector<String> {
  Vector<String> labels;
  for (const Whole size : SPECTRUM::SIZES)
    labels.push_back(std::format("{}", size));
  return labels;
}

auto scales() -> Vector<String> { return TEXT::GET::strings(::SCALES); }

auto sized() -> Whole {
  return std::ranges::find(SPECTRUM::SIZES, WAVE::settings().size) -
         std::begin(SPECTRUM::SIZES);
}

auto scaled() -> Whole { return WAVE::settings().scale; }

constexpr Row ROWS[] = {
  {::NAMES[::WINDOW], ::sizes,
   [](LANE::Face &one) -> Whole & { return one.size; }, ::sized,
   []() -> Vector<String> { return {TEXT::get(::TIP)}; }},
  {::NAMES[::SCALE], ::scales,
   [](LANE::Face &one) -> Whole & { return one.scale; }, ::scaled,
   []() -> Vector<String> { return VIEWS::TOOLTIPS::filled(::SCALES); }}};

template <Whole At>
auto published() -> AUDIO::PLUGIN::Control {
  const Vector<String> labels = ::ROWS[At].labels();
  const Whole steps = labels.size() - 1;
  return {.steps = steps, .labels = labels, .most = Float(steps)};
}

template <Whole At>
auto fetched() -> Float {
  return Float(::ROWS[At].chosen());
}

template <Whole At>
void stated(Float value) {
  ::ROWS[At].field(LANE::faced(WAVE::laned())) =
    RIG::stepped(::published<At>(), value);
}

template <Whole At>
auto source() -> RIG::Source {
  return {
    .name = ::ROWS[At].name,
    .published = ::published<At>,
    .read = ::fetched<At>,
    .write = ::stated<At>};
}

}  // namespace

auto SOUND::VIEWS::WAVE::DETAIL::sources() -> Vector<RIG::Source> {
  if (!show().cells) return {};
  return {::source<::WINDOW>(), ::source<::SCALE>()};
}

auto SOUND::VIEWS::WAVE::DETAIL::hinted(Whole at) -> Vector<String> {
  return at < std::size(::ROWS) ? ::ROWS[at].hints() : Vector<String>{};
}
