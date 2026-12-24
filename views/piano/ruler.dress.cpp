// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/ladder.hpp>
#include <island/gui/nga.hpp>
#include <island/gui/playhead.hpp>

#include "../../score.hpp"
#include "../../transport.hpp"
#include "piano.bench.hpp"
#include "piano.ruler.hpp"
#include "piano.spans.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace RULER = SOUND::VIEWS::ROLL::RULER;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr STRING::Hot HEADED = "head";
constexpr STRING::Hot CAPPED = "rulerhead";
constexpr Float HAIR = 2.0f;
constexpr Float CAP = 6.0f;
constexpr Float OVER = 1.0f;
constexpr Float NORTH = 0.0f;

auto depth(GUI::Handle page) -> Float {
  return GUI::GET::measured(page, ROLL::strip().c_str()).h;
}

void stand(GUI::Handle page, const RULER::Band &band, const String &id) {
  RULER::Seat &seat = RULER::seat(band.id);
  if (seat.capped) return;
  RULER::place(page, band.id, "panel", id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{::CAPPED});
  GUI::set(page, id.c_str(), GUI::Depth{::OVER});
  seat.capped = true;
}

}  // namespace

void SOUND::VIEWS::ROLL::RULER::dress(
  const Band &band, const GUI::SAC::LADDER::Rung &step,
  const Vector<GUI::SAC::LADDER::Mark> &dressed) {
  const GUI::Handle page = VIEWS::document();
  const Float scale = scaled();
  const Float deep = ::depth(page);
  const Float hair = SYSTEMS::GET::wrapped() ? ::NORTH : ::HAIR;
  for (Whole at = 0; at < dressed.size(); ++at) {
    const String id = tick(band.id, at);
    GUI::set(
      page, id.c_str(),
      GUI::Position{RULER::at(band, dressed[at].at), ::NORTH});
    const Whole span = VIEWS::spanned(dressed, at, step.span);
    GUI::set(
      page, id.c_str(), GUI::Extent{wide(dressed[at].at, span) * scale, deep});
    GUI::set(page, cell(id, MARKED).c_str(), GUI::Extent{hair, deep});
    GUI::set(page, cell(id, LABELED).c_str(), GUI::Text{dressed[at].label});
  }
}

void SOUND::VIEWS::ROLL::RULER::located(
  const Band &band, const Vector<GUI::SAC::LADDER::Mark> &dressed) {
  const GUI::Handle page = VIEWS::document();
  for (Whole at = 0; at < dressed.size(); ++at)
    if (GUI::GET::clicked(page, tick(band.id, at).c_str()))
      TRANSPORT::locate(
        SCORE::framed(
          dressed[at].at < 0 ? 0 : Whole(dressed[at].at),
          TRANSPORT::held().tempos));
}

void SOUND::VIEWS::ROLL::RULER::capped(const Band &band) {
  const GUI::Handle page = VIEWS::document();
  const Float west = GUI::NGA::GET::pan(page, board().c_str()).x;
  const SYSTEMS::Place clock = SYSTEMS::placed(opened(VIEWS::clock()));
  const GUI::SAC::PLAYHEAD::Mark mark =
    GUI::SAC::PLAYHEAD::stripcap(clock.x, west, scaled(), ::CAP);
  const String id = band.id + "." + ::HEADED;
  const Flag holds = band.system == clock.system;
  const Float off = GUI::GET::measured(page, band.id.c_str()).w;
  ::stand(page, band, id);
  GUI::set(page, id.c_str(), GUI::Visibility{holds});
  GUI::set(page, id.c_str(), GUI::Position{holds ? mark.at : off, ::NORTH});
  GUI::set(page, id.c_str(), GUI::Extent{mark.wide, ::depth(page)});
}
