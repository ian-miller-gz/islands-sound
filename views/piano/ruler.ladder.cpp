// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/ladder.hpp>
#include <island/gui/nga.hpp>

#include "../../transport.hpp"
#include "../views.ruler.hpp"
#include "piano.bench.hpp"
#include "piano.ruler.hpp"
#include "piano.tape.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot BEATS = "beat";
constexpr STRING::Hot BARS = "bar";
constexpr Whole COARSER = 2;
constexpr Whole FINEST = PULSES / 16;

auto barred(Whole pulses) -> String {
  return VIEWS::numbered(VIEWS::ROLL::sections(), Integer(pulses));
}

auto beaten(Whole pulses) -> String {
  const TRANSPORT::Section one =
    VIEWS::standing(VIEWS::ROLL::sections(), pulses);
  const Whole into = pulses - one.at;
  if (one.bar == 0 || into % one.bar % one.beat != 0) return String();
  const Whole bar = one.bars + into / one.bar + 1;
  const Whole beat = into % one.bar / one.beat;
  return beat == 0 ? std::to_string(bar) : std::format("{}.{}", bar, beat + 1);
}

auto shown() -> Float { return VIEWS::ROLL::window().w * VIEWS::ROLL::grain(); }

auto ladder(const TRANSPORT::Section &one) -> Vector<GUI::SAC::LADDER::Rung> {
  Vector<GUI::SAC::LADDER::Rung> rungs;
  const Float seen = ::shown();
  const Whole bar = one.bar;
  for (Whole span = ::FINEST; span < one.beat; span *= ::COARSER)
    rungs.push_back({span, ::BEATS, ::beaten});
  for (Whole span = one.beat; span > 0 && span < bar && bar % span == 0;
       span *= ::COARSER)
    rungs.push_back({span, ::BEATS, ::barred});
  for (Whole span = bar; span > 0; span *= ::COARSER) {
    rungs.push_back({span, ::BARS, ::barred});
    if (Float(span) >= seen) break;
  }
  return rungs;
}

auto west() -> Float {
  return GUI::NGA::GET::pan(VIEWS::document(), VIEWS::ROLL::board().c_str()).x;
}

}  // namespace

auto SOUND::VIEWS::ROLL::RULER::rung() -> GUI::SAC::LADDER::Rung {
  if (papered()) return {opening().beat, ::BEATS, ::barred};
  return GUI::SAC::LADDER::climb(
    ::ladder(opening()), scaled() / grain(), CROWD);
}

auto SOUND::VIEWS::ROLL::sections() -> Vector<TRANSPORT::Section> {
  return TRANSPORT::sections();
}

auto SOUND::VIEWS::ROLL::opening() -> TRANSPORT::Section {
  const Float pan =
    papered() ? Float(SYSTEMS::GET::seen().from) : ::west() * grain();
  return VIEWS::standing(sections(), pan <= 0.0f ? 0 : Whole(pan));
}

auto SOUND::VIEWS::ROLL::RULER::marks(const Band &band)
  -> Vector<GUI::SAC::LADDER::Mark> {
  if (!answers()) return {};
  if (papered()) return paced(band);
  return VIEWS::dressed(
    sections(), ::ladder, scaled() / grain(), CROWD, band.from, band.seen);
}

void SOUND::VIEWS::ROLL::ruler(SHELL::Session &session) {
  const GUI::SAC::LADDER::Rung step = RULER::rung();
  const RULER::Band front = RULER::bands().front();
  const Vector<GUI::SAC::LADDER::Mark> dressed = RULER::marks(front);
  session.print(
    std::format(
      "ruler rung {} span {} beat {} bar {}", String(step.name), step.span,
      opening().beat, opening().numerator));
  session.print(
    std::format(
      "ruler marks {} first {}", RULER::seat(front.id).ticks.lit,
      dressed.empty() ? Integer(0) : dressed.front().at));
}
