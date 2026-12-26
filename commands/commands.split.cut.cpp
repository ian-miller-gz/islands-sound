// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../inventory.hpp"
#include "../kind.hpp"
#include "../score.hpp"
#include "../transport.hpp"
#include "commands.split.hpp"

namespace {
using namespace SOUND;
using Clip = ARRANGEMENT::TRACK::LANE::Clip;
namespace RATIO = SOUND::TIMELINE::RATIO;

auto lasts(Whole stock) -> Whole {
  const Flag rough = INVENTORY::held().stocks[stock].take.rough;
  if (rough && TIMELINE::DERIVE::deferred()) return 0;
  return TIMELINE::READING::carried(stock);
}

auto opened(const Clip &span, Whole kind, Whole cut) -> Whole {
  if (kind == KIND::NOTES)
    return span.from + TRANSPORT::pulsed(span.at + cut) -
           TRANSPORT::pulsed(span.at);
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  if (kind != KIND::AUDIO || span.stock >= stocks.size())
    return span.from + cut;
  const Whole carried = ::lasts(span.stock);
  const Whole cycle = RATIO::lasting(span, carried);
  const Whole opens = RATIO::lasting(span, span.from) + cut;
  if (cycle != 0 && opens % cycle == 0) return 0;
  return RATIO::advanced(span, carried, Integer(cut));
}

}  // namespace

auto SOUND::COMMANDS::SPLIT::cut(const Clip &span, Whole kind, Whole at)
  -> Vector<Clip> {
  Clip first = span, second = span;
  first.frames = at - span.at;
  first.out = {};
  first.in.frames = std::min(first.in.frames, first.frames);
  second.at = at;
  second.frames = span.frames - first.frames;
  second.from = ::opened(span, kind, first.frames);
  second.in = {};
  second.out.frames = std::min(second.out.frames, second.frames);
  return {first, second};
}
