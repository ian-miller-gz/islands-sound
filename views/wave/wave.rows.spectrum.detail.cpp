// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <iterator>

#include "../lane/lane.face.hpp"
#include "wave.rows.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;
namespace LANE = SOUND::VIEWS::LANE;
namespace RIG = SOUND::VIEWS::RIG;

enum : Whole { WINDOW, SCALE };
constexpr STRING::Hot SCALES[] = {"Linear", "Log", "Mel"};
static_assert(std::size(SCALES) == std::size(SPECTRUM::SCALES));

struct Row {
  STRING::Hot name = "";
  auto (*labels)() -> Vector<String> = nullptr;
  Whole &(*field)(LANE::Face &) = nullptr;
  auto (*chosen)() -> Whole = nullptr;
};

auto sizes() -> Vector<String> {
  Vector<String> labels;
  for (const Whole size : SPECTRUM::SIZES)
    labels.push_back(std::format("{}", size));
  return labels;
}

auto scales() -> Vector<String> {
  return {std::begin(::SCALES), std::end(::SCALES)};
}

auto sized() -> Whole {
  return std::ranges::find(SPECTRUM::SIZES, WAVE::settings().size) -
         std::begin(SPECTRUM::SIZES);
}

auto scaled() -> Whole { return WAVE::settings().scale; }

constexpr Row ROWS[] = {
  {"Window", ::sizes, [](LANE::Face &one) -> Whole & { return one.size; },
   ::sized},
  {"Scale", ::scales, [](LANE::Face &one) -> Whole & { return one.scale; },
   ::scaled}};

template <Whole At>
auto published() -> AUDIO::PLUGIN::Control {
  const Vector<String> labels = ::ROWS[At].labels();
  const Whole steps = labels.size() - 1;
  return {.steps = steps, .labels = labels, .most = Float(steps)};
}

template <Whole At>
auto read() -> Float {
  return Float(::ROWS[At].chosen());
}

template <Whole At>
void write(Float value) {
  ::ROWS[At].field(LANE::faced(WAVE::laned())) =
    RIG::stepped(::published<At>(), value);
}

template <Whole At>
auto source() -> RIG::Source {
  return {
    .name = ::ROWS[At].name,
    .published = ::published<At>,
    .read = ::read<At>,
    .write = ::write<At>};
}

void door(GUI::Handle page, Whole row, const RIG::Source &source) {
  const String cell = std::format("{}.{}", WAVE::ROWS, row);
  const Whole taken = VIEWS::MENU::taken(cell.c_str());
  if (taken != NONE) source.write(Float(taken));
  if (!GUI::GET::visibility(page, cell.c_str())) return;
  const String door = cell + "." + RIG::STEPPED;
  GUI::set(page, door.c_str(), GUI::Visibility{true});
  if (RIG::asked(page, cell))
    VIEWS::MENU::raise(source.published().labels, cell.c_str(), door.c_str());
}

}  // namespace

auto SOUND::VIEWS::WAVE::DETAIL::sources() -> Vector<RIG::Source> {
  if (!show().cells) return {};
  return {::source<::WINDOW>(), ::source<::SCALE>()};
}

void SOUND::VIEWS::WAVE::DETAIL::doors(GUI::Handle page, Whole first) {
  const Vector<RIG::Source> rows = sources();
  for (Whole row = 0; row < rows.size(); ++row)
    ::door(page, first + row, rows[row]);
}
