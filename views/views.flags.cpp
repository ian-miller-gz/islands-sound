// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../transport.hpp"
#include "views.flags.internal.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;
namespace FLAGS = SOUND::VIEWS::FLAGS;
using VIEWS::Cloth;

constexpr Flag OVER = true;
constexpr Flag UNDER = false;
constexpr Flag WORDED = true;
constexpr STRING::Hot IDLE = "cycleidle";

void lay(const String &id, Flag shown, GUI::Position at, GUI::Extent size) {
  const GUI::Handle page = VIEWS::document();
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
  if (id != VIEWS::carried()) GUI::set(page, id.c_str(), at);
  GUI::set(page, id.c_str(), size);
}

void washes(
  const FLAGS::Seat &seat, Float west, Float scale, Float down,
  VIEWS::Fold fold, Vector<Cloth> &row) {
  const Vector<Span> &loops = TRANSPORT::held().loops;
  const Span force = TRANSPORT::cycled();
  for (Whole at = 0; at < loops.size(); ++at) {
    const Whole opens = VIEWS::framed(loops[at].from);
    const Whole closes = VIEWS::framed(loops[at].to);
    const Float from = fold(Float(opens), west, scale);
    const Float to = fold(Float(closes), west, scale);
    const Flag wraps =
      TRANSPORT::held().looping && opens == force.from && closes == force.to;
    const String id = FLAGS::numbered(seat.strip, VIEWS::CYCLE, at);
    const String span = id + "." + FLAGS::SPAN;
    ::lay(span, true, {from, down}, {to - from, VIEWS::BAND});
    GUI::set(
      VIEWS::document(), span.c_str(),
      GUI::Style{wraps ? VIEWS::CYCLE : ::IDLE});
    row.push_back(
      {id + "." + VIEWS::OPENED,
       {.place = from, .above = ::UNDER, .worded = ::WORDED},
       id,
       loops[at].text});
    row.push_back(
      {id + "." + VIEWS::CLOSED,
       {.place = to, .closing = true, .above = ::UNDER}});
  }
}

void posts(
  const FLAGS::Seat &seat, Float west, Float scale, VIEWS::Fold fold,
  Vector<Cloth> &row) {
  const Vector<Tag> &tags = TRANSPORT::held().tags;
  for (Whole at = 0; at < tags.size(); ++at) {
    const String id = FLAGS::numbered(seat.strip, VIEWS::TAG, at);
    const Float place = fold(Float(VIEWS::framed(tags[at].at)), west, scale);
    row.push_back(
      {id,
       {.place = place, .above = ::OVER, .worded = ::WORDED},
       id,
       tags[at].text});
  }
}

void bounds(
  const String &strip, Float west, Float scale, VIEWS::Fold fold,
  Vector<Cloth> &row) {
  const Span &ends = TRANSPORT::held().ends;
  const Flag stands = ends.to > ends.from;
  const Float from = fold(Float(VIEWS::framed(ends.from)), west, scale);
  const Float to = fold(Float(VIEWS::framed(ends.to)), west, scale);
  row.push_back(
    {FLAGS::named(strip, VIEWS::ENDS, VIEWS::OPENED),
     {.place = from, .shown = stands, .above = ::OVER, .wide = VIEWS::ENDED}});
  row.push_back(
    {FLAGS::named(strip, VIEWS::ENDS, VIEWS::CLOSED),
     {.place = to,
      .shown = stands,
      .closing = true,
      .above = ::OVER,
      .wide = VIEWS::ENDED}});
}

}  // namespace

void SOUND::VIEWS::flagged(
  const String &strip, Float west, Float scale, Float down, Fold fold) {
  FLAGS::Seat &seat = FLAGS::seated(strip);
  const Setting &setting = TRANSPORT::held();
  FLAGS::loops(seat, setting.loops.size());
  FLAGS::tags(seat, setting.tags.size());
  Vector<Cloth> above, under;
  ::bounds(strip, west, scale, fold, above);
  ::posts(seat, west, scale, fold, above);
  ::washes(seat, west, scale, down, fold, under);
  flown(strip, above);
  flown(strip, under);
}
