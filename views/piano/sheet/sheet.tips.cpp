// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Chord;

constexpr Float LONG = 7.0f, SHORT = 5.75f, MORE = 1.0f, STEEP = 2.0f;
constexpr Float SHARE = 0.5f, SNAP = 0.5f, HALF = 0.5f, TIGHT = 1.0f;
constexpr Whole FEW = 2;

struct Beam {
  Vector<Chord *> chords;
  Float slope = 0.0f, west = 0.0f, tip = 0.0f;
};

auto extra(const Chord &chord) -> Float {
  return chord.flags > ::FEW ? Float(chord.flags - ::FEW) * ::MORE : 0.0f;
}

auto near(const Chord &chord) -> Float {
  return Float(chord.down ? chord.heads.back().seat : chord.heads.front().seat);
}

auto way(const Chord &chord) -> Float { return chord.down ? 1.0f : -1.0f; }

auto alone(const Chord &chord, Float middle) -> Float {
  const Float tip = ::near(chord) + ::way(chord) * (::LONG + ::extra(chord));
  if (chord.paired) return tip;
  return chord.down ? std::max(tip, middle) : std::min(tip, middle);
}

auto level(const Beam &beam) -> Flag {
  const Float way = ::way(*beam.chords.front());
  const Float ends = std::max(
    way * ::near(*beam.chords.front()), way * ::near(*beam.chords.back()));
  for (Whole at = 1; at + 1 < beam.chords.size(); ++at)
    if (way * ::near(*beam.chords[at]) >= ends) return true;
  return false;
}

void hung(Beam &beam, const SHEET::Measure &measure, Float middle) {
  const auto x = [&](const Chord *one) {
    return measure.columns[one->column].x;
  };
  const Chord &first = *beam.chords.front(), &last = *beam.chords.back();
  const Float way = ::way(first), run = x(&last) - x(&first);
  const Float climb =
    std::clamp((::near(last) - ::near(first)) * ::SHARE, -::STEEP, ::STEEP);
  beam.slope = ::level(beam) || run < ::TIGHT ? 0.0f : climb / run;
  Float tip = way * ::alone(first, middle);
  for (const Chord *one : beam.chords) {
    const Float along = beam.slope * (x(one) - x(&first));
    const Float least = one->flags > 1 ? ::LONG - HALF : ::SHORT;
    tip = std::max(tip, way * (::near(*one) - along) + least + ::extra(*one));
    if (!one->paired) tip = std::max(tip, way * (middle - along));
  }
  beam.tip = way * std::ceil(tip / ::SNAP) * ::SNAP;
  for (Chord *one : beam.chords)
    one->tip = beam.tip + beam.slope * (x(one) - x(&first));
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::tipped(
  Measure &measure, const Vector<Stave> &staves) {
  std::map<Whole, Beam> beams;
  const auto middle = [&](const Chord &chord) {
    return Float(staves[chord.staff].top + SPAN / ::FEW);
  };
  for (Chord &chord : measure.chords) {
    if (chord.rest) continue;
    chord.tip = ::alone(chord, middle(chord));
    if (chord.group != NONE) beams[chord.group].chords.push_back(&chord);
  }
  for (auto &[group, beam] : beams)
    ::hung(beam, measure, middle(*beam.chords.front()));
}
