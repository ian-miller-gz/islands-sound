// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/nga.hpp>

#include "../../transport.hpp"
#include "../views.cycle.hpp"
#include "../views.flags.internal.hpp"
#include "piano.ruler.hpp"
#include "piano.spans.hpp"
#include "piano.touch.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace RULER = SOUND::VIEWS::ROLL::RULER;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

auto pan() -> GUI::NGA::Pan {
  return GUI::NGA::GET::pan(VIEWS::document(), ROLL::board().c_str());
}

auto head() -> Float { return RULER::top(SYSTEMS::GET::held(::pan().y)); }

auto stood(Whole system, Whole pulse, Float west, Float scale)
  -> GUI::Position {
  const Float x = SYSTEMS::edged(system, pulse);
  return {(x - west) * scale, RULER::top(system) - ::head()};
}

auto pulsed(Whole pulses) -> Whole {
  return ROLL::opened(VIEWS::framed(pulses));
}

auto span(const String &front, Whole at) -> String {
  return std::format(
    "{}.{}.{}.{}", front, VIEWS::CYCLE, at, VIEWS::FLAGS::SPAN);
}

}  // namespace

auto SOUND::VIEWS::ROLL::RULER::at(const Band &band, Integer pulses) -> Float {
  const GUI::Handle page = VIEWS::document();
  const Float west = ::pan().x;
  if (pulses < 0) return (Float(pulses) / grain() - west) * scaled();
  const SYSTEMS::Place place = SYSTEMS::placed(Whole(pulses));
  if (place.system != band.system)
    return GUI::GET::measured(page, band.id.c_str()).w;
  return (place.x - west) * scaled();
}

auto SOUND::VIEWS::ROLL::RULER::banded(Float frames, Float west, Float scale)
  -> GUI::Position {
  const Whole pulse = opened(Whole(frames));
  return ::stood(SYSTEMS::placed(pulse).system, pulse, west, scale);
}

auto SOUND::VIEWS::ROLL::RULER::shut(Float frames, Float west, Float scale)
  -> GUI::Position {
  const Whole pulse = opened(Whole(frames));
  const Whole last = pulse == 0 ? 0 : pulse - 1;
  return ::stood(SYSTEMS::placed(last).system, pulse, west, scale);
}

auto SOUND::VIEWS::ROLL::RULER::unbanded(
  GUI::Position point, Float west, Float scale) -> Whole {
  const GUI::Handle page = VIEWS::document();
  const Float north = GUI::GET::position(page, board().c_str()).y;
  const Float down = (point.y + ::head() - north) / scale + ::pan().y;
  const Whole pulse = SYSTEMS::bounded({point.x / scale + west, down});
  return TRANSPORT::snapped(pulse, HANDS::snapping());
}

void SOUND::VIEWS::ROLL::RULER::washed(const Band &front) {
  const GUI::Handle page = VIEWS::document();
  const Float west = ::pan().x;
  const Float down =
    GUI::GET::measured(page, strip().c_str()).h - VIEWS::BAND - front.top;
  const Vector<SOUND::Span> &loops = TRANSPORT::held().loops;
  for (Whole at = 0; at < loops.size(); ++at) {
    Vector<SYSTEMS::Piece> pieces =
      SYSTEMS::cut(::pulsed(loops[at].from), ::pulsed(loops[at].to));
    for (SYSTEMS::Piece &piece : pieces)
      piece = {
        piece.system, (piece.from - west) * scaled(),
        (piece.to - west) * scaled(), top(piece.system) + down, VIEWS::BAND};
    const String id = ::span(front.id, at);
    const SYSTEMS::Piece &first = pieces.front();
    GUI::set(page, id.c_str(), GUI::Position{first.from, first.top});
    GUI::set(page, id.c_str(), GUI::Extent{first.to - first.from, VIEWS::BAND});
    SYSTEMS::hung(page, id, pieces, {VIEWS::washed(at)});
  }
}
