// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../transport.hpp"
#include "../views.cycle.hpp"
#include "../views.flags.internal.hpp"
#include "piano.bench.hpp"
#include "piano.ruler.hpp"
#include "piano.spans.hpp"
#include "piano.tape.hpp"
#include "piano.touch.hpp"

namespace {
using namespace SOUND;
namespace RULER = SOUND::VIEWS::ROLL::RULER;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

struct Folds {
  VIEWS::Fold fold = nullptr;
  VIEWS::Unfold unfold = nullptr;
  VIEWS::Fold shut = nullptr;
  void (*washed)(const RULER::Band &front) = nullptr;
};

void still(const RULER::Band &) {}

constexpr Folds FOLDS[] = {
  {RULER::folded, RULER::unfolded, nullptr, ::still},
  {RULER::banded, RULER::unbanded, RULER::shut, RULER::washed}};

auto folds() -> const Folds & {
  return ::FOLDS[Whole(SYSTEMS::GET::wrapped())];
}

auto down() -> Float {
  return GUI::GET::measured(VIEWS::document(), VIEWS::ROLL::strip().c_str()).h -
         VIEWS::BAND;
}

auto west() -> Float {
  return GUI::NGA::GET::pan(VIEWS::document(), VIEWS::ROLL::board().c_str()).x;
}

}  // namespace

auto SOUND::VIEWS::ROLL::RULER::placed(Float pulses, Float west, Float scale)
  -> Float {
  return (pulses / grain() - west) * scale;
}

auto SOUND::VIEWS::ROLL::RULER::wide(Integer at, Whole span) -> Float {
  const Whole from = at < 0 ? 0 : Whole(at);
  const SYSTEMS::Piece piece = SYSTEMS::cut(from, from + span).front();
  return piece.to - piece.from;
}

auto SOUND::VIEWS::ROLL::RULER::folded(Float frames, Float west, Float scale)
  -> GUI::Position {
  return {placed(Float(opened(Whole(frames))), west, scale)};
}

auto SOUND::VIEWS::ROLL::RULER::unfolded(
  GUI::Position place, Float west, Float scale) -> Whole {
  const Float across = place.x / scale + west;
  const Whole pulse = across <= 0.0f ? 0 : Whole(across * grain());
  return TRANSPORT::snapped(pulse, HANDS::snapping());
}

void SOUND::VIEWS::ROLL::RULER::cycle(
  const Vector<Band> &bands, const GUI::SAC::LADDER::Rung &step) {
  const Band &front = bands.front();
  lit(bands, papered() && answers());
  if (!answers()) return bared(bands);
  const ::Folds &laid = ::folds();
  VIEWS::handled(front.id, ::west(), scaled(), laid.unfold);
  VIEWS::flagged(
    front.id, ::west(), scaled(), ::down(), laid.fold, laid.shut,
    !MODE::editing());
  laid.washed(front);
  for (const Band &band : bands) asked(band, step);
}

void SOUND::VIEWS::ROLL::RULER::bared(const Vector<Band> &bands) {
  const Band &front = bands.front();
  const ::Folds &laid = ::folds();
  VIEWS::cloaked(front.id, ::west(), scaled(), ::down(), laid.fold, laid.shut);
  laid.washed(front);
  for (const Band &band : bands) VIEWS::CHANGES::shed(tape(band));
}

void SOUND::VIEWS::ROLL::cycle(SHELL::Session &session) {
  const RULER::Band front = RULER::bands().front();
  const Whole cells = RULER::seat(front.id).cells;
  VIEWS::flagged(session, cells, ::west(), scaled(), ::folds().fold);
  VIEWS::CHANGES::state(session, RULER::tape(front));
}
