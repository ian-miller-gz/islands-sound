// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../transport.hpp"
#include "views.flags.internal.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;
namespace FLAGS = SOUND::VIEWS::FLAGS;
using VIEWS::Cloth;
using VIEWS::Flight;

constexpr Flag OVER = true;
constexpr Flag WORDED = true;

auto flight(const FLAGS::Laid &laid, Whole frames) -> Flight {
  const GUI::Position at = FLAGS::placed(laid, frames);
  return {.place = at.x, .above = ::OVER, .down = at.y, .free = laid.free};
}

void posts(
  const FLAGS::Seat &seat, const FLAGS::Laid &laid, Vector<Cloth> &row) {
  const Vector<Tag> &tags = TRANSPORT::held().tags;
  for (Whole at = 0; at < tags.size(); ++at) {
    const String id = FLAGS::numbered(seat.strip, VIEWS::TAG, at);
    Flight flight = ::flight(laid, VIEWS::framed(tags[at].at));
    flight.worded = ::WORDED;
    row.push_back({id, flight, id, tags[at].text});
  }
}

void bounds(const FLAGS::Laid &laid, Vector<Cloth> &row) {
  const Span &ends = TRANSPORT::held().ends;
  Flight from = ::flight(laid, VIEWS::framed(ends.from));
  Flight to = ::flight(laid, VIEWS::framed(ends.to));
  from.shown = to.shown = ends.to > ends.from;
  from.wide = to.wide = VIEWS::ENDED;
  to.closing = true;
  row.push_back({FLAGS::named(laid.strip, VIEWS::ENDS, VIEWS::OPENED), from});
  row.push_back({FLAGS::named(laid.strip, VIEWS::ENDS, VIEWS::CLOSED), to});
}

}  // namespace

auto SOUND::VIEWS::FLAGS::placed(const Laid &laid, Whole frames)
  -> GUI::Position {
  return laid.fold(Float(frames), laid.west, laid.scale);
}

void SOUND::VIEWS::flagged(
  const String &strip, Float west, Float scale, Float down, Fold fold,
  Flag free) {
  FLAGS::Seat &seat = FLAGS::seated(strip);
  const Setting &setting = TRANSPORT::held();
  FLAGS::loops(seat, setting.loops.size());
  FLAGS::tags(seat, setting.tags.size());
  const FLAGS::Laid laid{strip, west, scale, fold, free};
  Vector<Cloth> above, under;
  ::bounds(laid, above);
  ::posts(seat, laid, above);
  FLAGS::washes(seat, laid, down, under);
  flown(strip, above);
  flown(strip, under);
}
