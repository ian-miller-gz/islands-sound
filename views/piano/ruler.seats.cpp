// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.ruler.hpp"

namespace {
using namespace SOUND;
namespace RULER = SOUND::VIEWS::ROLL::RULER;

VIEWS::Sided<Vector<RULER::Seat>> stood;
VIEWS::Sided<Whole> born;

}  // namespace

auto SOUND::VIEWS::ROLL::RULER::seat(const String &band) -> Seat & {
  if (VIEWS::reborn(::born())) ::stood().clear();
  for (Seat &one : ::stood())
    if (one.id == band) return one;
  ::stood().push_back(Seat{band});
  return ::stood().back();
}

auto SOUND::VIEWS::ROLL::RULER::seats() -> Vector<Seat> & { return ::stood(); }
