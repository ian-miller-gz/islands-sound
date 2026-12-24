// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "../lane/lane.mark.hpp"
#include "piano.aim.hpp"
#include "piano.notice.hpp"
#include "piano.spans.hpp"

namespace {

using namespace SOUND;

auto stated(Whole stock) -> Whole {
  const Inventory &pool = INVENTORY::held();
  return stock < pool.stocks.size() ? pool.stocks[stock].length : 0;
}

}  // namespace

auto SOUND::VIEWS::ROLL::laned(Whole track) -> Whole {
  const LANE::Mark mark = LANE::edited(KIND::NOTES);
  return mark.track == track ? mark.lane : NONE;
}

auto SOUND::VIEWS::ROLL::spans() -> Vector<Span> {
  const LANE::Mark mark = LANE::edited(KIND::NOTES);
  const Inventory &pool = INVENTORY::held();
  Vector<Span> lit;
  for (const ARRANGEMENT::TRACK::LANE::Clip &span :
       TIMELINE::spans(mark.track, mark.lane))
    lit.push_back(
      {span.stock, opened(span.at), opened(span.at + span.frames),
       span.stock < pool.stocks.size() ? TIMELINE::called(pool, span)
                                       : String("?"),
       turned(span)});
  return lit;
}

auto SOUND::VIEWS::ROLL::turned(const LANE::Clip &span) -> Whole {
  const Whole closes = opened(span.at + span.frames);
  const Whole period = ::stated(span.stock);
  if (period == 0 || span.from >= period) return closes;
  return std::min(closes, opened(span.at) + period - span.from);
}

auto SOUND::VIEWS::ROLL::room(const Aim &aim, Whole pulse) -> Whole {
  const Whole open = aim.closes > pulse ? aim.closes - pulse : 0;
  if (aim.turns == 0) return open;
  return std::min(open, aim.turns - inside(aim, pulse));
}

void SOUND::VIEWS::ROLL::said(const String &text) {
  GUI::set(document(), NOTICE, GUI::Text{text});
}

auto SOUND::VIEWS::ROLL::aimed(Whole track, Whole at) -> Aim {
  const ARRANGEMENT::TRACK::LANE::Clip span =
    TIMELINE::covered(track, laned(track), at);
  if (span.stock == NONE) return {};
  return {
    span.stock, span.from, opened(span.at), opened(span.at + span.frames),
    ::stated(span.stock)};
}
