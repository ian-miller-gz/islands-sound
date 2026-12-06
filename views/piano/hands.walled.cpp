// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "piano.hands.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

auto spanned(const ROLL::Pip &pip) -> ROLL::Span {
  for (const ROLL::Span &span : ROLL::spans())
    if (span.stock == pip.stock && pip.at >= span.opens && pip.at < span.closes)
      return span;
  return {};
}

}  // namespace

auto SOUND::VIEWS::ROLL::HANDS::walled(const Vector<Pip> &pips, Integer by)
  -> Integer {
  for (const Pip &pip : pips) {
    const Span span = ::spanned(pip);
    if (span.stock == NONE) continue;
    const Integer west = Integer(span.opens) - Integer(pip.at);
    const Integer east = Integer(span.turns) - Integer(pip.at + pip.length);
    by = std::clamp(by, west, std::max<Integer>(east, 0));
  }
  return by;
}

auto SOUND::VIEWS::ROLL::HANDS::bounded(const Pip &pip, Whole length)
  -> Whole {
  const Span span = ::spanned(pip);
  if (span.stock == NONE || pip.at >= span.turns) return length;
  return std::min(length, span.turns - pip.at);
}

void SOUND::VIEWS::ROLL::HANDS::fenced(
  const Pip &leader, const Vector<Pip> &mates, GUI::Walls &walls) {
  const Span span = ::spanned(leader);
  if (span.stock == NONE) return;
  for (const Pip &mate : mates)
    if (mate.stock != NONE && ::spanned(mate).opens != span.opens) return;
  const Integer reach = Integer(span.closes - span.opens);
  walls.west = across(Whole(Integer(leader.at) + walled({leader}, -reach)));
  walls.east = across(Whole(Integer(leader.at) + walled({leader}, reach)));
}
