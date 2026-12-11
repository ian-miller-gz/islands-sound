// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "views.flags.internal.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;
namespace FLAGS = SOUND::VIEWS::FLAGS;

constexpr STRING::Hot LOOPED = "cycleflag";
constexpr STRING::Hot POSTED = "tagflag";
constexpr STRING::Hot BOUND = "endflag";
constexpr STRING::Hot PLATE = "panel";
constexpr Float ABOVE = 2.0f;
constexpr Flag WORDED = true;
constexpr Flag BARE = false;
constexpr STRING::Hot RULER = "ruler";

VIEWS::Sided<Vector<FLAGS::Seat>> seats;
VIEWS::Sided<Whole> born;

void place(
  const String &parent, const String &id, STRING::Hot kind, STRING::Hot dress) {
  const GUI::Handle page = VIEWS::document();
  GUI::NODES::create(page, parent.c_str(), kind, id.c_str());
  GUI::set(page, id.c_str(), GUI::Style{dress});
  GUI::set(page, id.c_str(), GUI::Depth{::ABOVE});
}

}  // namespace

auto SOUND::VIEWS::FLAGS::numbered(
  const String &strip, STRING::Hot kind, Whole at) -> String {
  return std::format("{}.{}.{}", strip, kind, at);
}

auto SOUND::VIEWS::FLAGS::named(
  const String &strip, STRING::Hot kind, STRING::Hot part) -> String {
  return std::format("{}.{}.{}", strip, kind, part);
}

auto SOUND::VIEWS::FLAGS::seated(const String &strip) -> Seat & {
  if (VIEWS::reborn(::born())) ::seats().clear();
  for (Seat &one : ::seats())
    if (one.strip == strip) return one;
  for (STRING::Hot end : {VIEWS::OPENED, VIEWS::CLOSED})
    VIEWS::hoist(
      strip, named(strip, VIEWS::ENDS, end), ::BOUND, ::BARE,
      named(::RULER, VIEWS::ENDS, end));
  ::seats().push_back(Seat{strip});
  return ::seats().back();
}

auto SOUND::VIEWS::FLAGS::stood() -> const Vector<Seat> & {
  return ::seats();
}

void SOUND::VIEWS::FLAGS::loops(Seat &seat, Whole count) {
  const GUI::Handle page = VIEWS::document();
  for (Whole at = count; at < seat.loops; ++at) {
    const String id = numbered(seat.strip, VIEWS::CYCLE, at);
    GUI::NODES::remove(page, (id + "." + SPAN).c_str());
    VIEWS::strike(id + "." + VIEWS::OPENED);
    VIEWS::strike(id + "." + VIEWS::CLOSED);
    VIEWS::unfield(id);
  }
  for (Whole at = seat.loops; at < count; ++at) {
    const String id = numbered(seat.strip, VIEWS::CYCLE, at);
    ::place(seat.strip, id + "." + SPAN, ::PLATE, VIEWS::CYCLE);
    VIEWS::hoist(
      seat.strip, id + "." + VIEWS::OPENED, ::LOOPED, ::WORDED,
      named(::RULER, VIEWS::CYCLE, VIEWS::OPENED));
    VIEWS::hoist(
      seat.strip, id + "." + VIEWS::CLOSED, ::LOOPED, ::BARE,
      named(::RULER, VIEWS::CYCLE, VIEWS::CLOSED));
    VIEWS::field(id + "." + VIEWS::OPENED, id);
  }
  seat.loops = count;
}

void SOUND::VIEWS::FLAGS::tags(Seat &seat, Whole count) {
  for (Whole at = count; at < seat.tags; ++at) {
    const String id = numbered(seat.strip, VIEWS::TAG, at);
    VIEWS::unfield(id);
    VIEWS::strike(id);
  }
  for (Whole at = seat.tags; at < count; ++at) {
    const String id = numbered(seat.strip, VIEWS::TAG, at);
    VIEWS::hoist(
      seat.strip, id, ::POSTED, ::WORDED,
      std::format("{}.{}", ::RULER, VIEWS::TAG));
    VIEWS::field(id, id);
  }
  seat.tags = count;
}
