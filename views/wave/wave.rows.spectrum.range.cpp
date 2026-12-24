// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../lane/lane.face.hpp"
#include "wave.rows.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;
namespace LANE = SOUND::VIEWS::LANE;
namespace RIG = SOUND::VIEWS::RIG;

enum : Whole { GAIN, RANGE };
constexpr STRING::Hot UNIT = "dB";
constexpr STRING::Hot NAMES[] = {"wave.rows.gain", "wave.rows.range"};
constexpr Float SILENT = 0.0f, LOUDEST = 60.0f;
constexpr Float NARROWEST = 20.0f, WIDEST = 120.0f;

struct Row {
  STRING::Hot name = "";
  Float least = 0.0f, most = 0.0f, resting = 0.0f;
  Float LANE::Face::* field = nullptr;
  Float SPECTRUM::Settings::* held = nullptr;
};

constexpr Row ROWS[] = {
  {::NAMES[::GAIN], ::SILENT, ::LOUDEST, SPECTRUM::GAIN, &LANE::Face::gain,
   &SPECTRUM::Settings::gain},
  {::NAMES[::RANGE], ::NARROWEST, ::WIDEST, SPECTRUM::RANGE, &LANE::Face::range,
   &SPECTRUM::Settings::range}};

template <Whole At>
auto published() -> AUDIO::PLUGIN::Control {
  return {
    .unit = ::UNIT,
    .resting = ::ROWS[At].resting,
    .least = ::ROWS[At].least,
    .most = ::ROWS[At].most};
}

template <Whole At>
auto fetched() -> Float {
  return WAVE::settings().*(::ROWS[At].held);
}

template <Whole At>
void stated(Float value) {
  LANE::faced(WAVE::laned()).*(::ROWS[At].field) =
    std::clamp(value, ::ROWS[At].least, ::ROWS[At].most);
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

auto SOUND::VIEWS::WAVE::LEGEND::sources() -> Vector<RIG::Source> {
  if (!WAVE::show().cells) return {};
  return {::source<::GAIN>(), ::source<::RANGE>(), chooser()};
}
