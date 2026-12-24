// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.bars.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

constexpr Whole WHOLE = 4 * PULSES, SHORTEST = PULSES / 8;
constexpr Whole HALVES = 2, THREE = 3, FOUR = 4;

struct Reach {
  Whole at = 0, run = 0, base = 0, dots = 0;
};

auto ended(const Reach &one) -> Whole { return one.at + one.run; }

auto simple(const SHEET::Bar &bar) -> Flag {
  return !SHEET::compound(bar.numerator, bar.denominator);
}

auto hides(const SHEET::Bar &bar, const Reach &one) -> Flag {
  if (bar.length != ::FOUR * bar.beat || one.at == 0) return false;
  const Whole middle = bar.length / ::HALVES;
  return one.at<middle && ::ended(one)> middle;
}

auto inside(const SHEET::Bar &bar, const Reach &one) -> Flag {
  return one.at / bar.beat == (::ended(one) - 1) / bar.beat;
}

auto silent(const SHEET::Bar &bar, const Reach &one) -> Flag {
  if (::inside(bar, one)) {
    if (one.dots != 0) return one.at % bar.beat == 0;
    return one.at % bar.beat % one.base == 0;
  }
  if (one.dots != 0 && ::simple(bar)) return false;
  const Flag even = bar.length % (one.run * ::HALVES) == 0;
  return one.at % one.run == 0 && (even || one.run == bar.length);
}

auto sounding(const SHEET::Bar &bar, const Reach &one) -> Flag {
  if (::inside(bar, one)) return true;
  if (one.at % bar.beat == 0 && one.run % bar.beat == 0) return true;
  if (!::simple(bar) || ::hides(bar, one)) return false;
  const Whole half = bar.beat / ::HALVES;
  return one.at % half == 0 && one.run % half == 0 &&
         one.run <= bar.beat + half;
}

auto longest(const SHEET::Bar &bar, Whole at, Whole to, Flag rest) -> Reach {
  for (Whole base = ::WHOLE; base >= ::SHORTEST; base /= ::HALVES)
    for (const Whole dots : {1, 0}) {
      const Reach one = {at, base + dots * base / ::HALVES, base, dots};
      if (::ended(one) > to) continue;
      if (rest ? ::silent(bar, one) : ::sounding(bar, one)) return one;
    }
  return {at, to - at, ::SHORTEST, 0};
}

auto triple(const Vector<SHEET::Triplet> &triplets, Whole at)
  -> const SHEET::Triplet * {
  for (const SHEET::Triplet &one : triplets)
    if (at >= one.at && at < one.close) return &one;
  return nullptr;
}

auto third(const SHEET::Triplet &three, Whole at, Whole to) -> SHEET::Piece {
  const Whole run = std::min(to, three.close) - at;
  const Whole wide = three.close - three.at;
  if (run == wide) return {at, run, wide, 0};
  return {at, run, run * ::THREE / ::HALVES, 0, true, three.at};
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::pieces(
  const Bar &bar, Whole from, Whole to, Flag rest,
  const Vector<Triplet> &triplets) -> Vector<Piece> {
  Vector<Piece> found;
  while (from < to) {
    if (const Triplet *three = ::triple(triplets, from); three != nullptr) {
      found.push_back(::third(*three, from, to));
    } else {
      Whole wall = to;
      for (const Triplet &one : triplets)
        if (one.at > from) wall = std::min(wall, one.at);
      const Reach one = ::longest(bar, from, wall, rest);
      found.push_back({from, one.run, one.base, one.dots});
    }
    from += std::max(found.back().run, ::SHORTEST);
  }
  return found;
}
