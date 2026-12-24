// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>
#include <span>

#include "../../inventory.hpp"
#include "easel.draft.hpp"

namespace {
using namespace SOUND;
using VIEWS::SIGNALS::Aim;
using VIEWS::SIGNALS::Point;
using Run = std::span<const Point>;

constexpr STRING::Hot DREW = "draw";

auto apart(const Point &one, const Point &two) -> Flag {
  const Aim here = VIEWS::SIGNALS::aimed(one.at);
  const Aim there = VIEWS::SIGNALS::aimed(two.at);
  return here.stock != there.stock || here.opens != there.opens;
}

auto lay(const Aim &aim, const Point &point) -> Whole {
  const Whole at = VIEWS::SIGNALS::inside(aim, point.at);
  const Whole held = VIEWS::SIGNALS::covered(aim.stock, at);
  if (held != NONE) INVENTORY::erase(aim.stock, held);
  return VIEWS::SIGNALS::write(
           aim.stock, {at, point.value, point.shape, point.bend})
           ? 1
           : 0;
}

auto landed(const Run &run) -> Whole {
  const Aim aim = VIEWS::SIGNALS::aimed(run.front().at);
  if (aim.stock == NONE) return 0;
  Whole laid = 0;
  HISTORY::take(aim.stock, INVENTORY::held().stocks[aim.stock]);
  VIEWS::SIGNALS::clear(
    aim.stock, VIEWS::SIGNALS::inside(aim, run.front().at),
    VIEWS::SIGNALS::inside(aim, run.back().at));
  for (const Point &point : run) laid += ::lay(aim, point);
  HISTORY::wrote(::DREW, aim.stock, INVENTORY::held().stocks[aim.stock]);
  return laid;
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::landed() -> Whole {
  const Vector<Point> drawn = DRAFT::laid();
  Whole laid = 0;
  HISTORY::begin();
  for (Whole from = 0, to = 0; from < drawn.size(); from = to) {
    for (to = from + 1; to < drawn.size(); ++to)
      if (::apart(drawn[from], drawn[to])) break;
    laid += ::landed(Run(drawn).subspan(from, to - from));
  }
  begun();
  HISTORY::end();
  return laid;
}
