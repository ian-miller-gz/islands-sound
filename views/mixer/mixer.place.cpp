// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <iterator>

#include "mixer.internal.hpp"
#include "mixer.scale.hpp"

namespace {
using namespace SOUND;
namespace MIXER = SOUND::VIEWS::MIXER;
using MIXER::Seat;

constexpr Float STRIPE = 4.0f, NAMED = 7.0f;
constexpr Float GAP = 6.0f;
constexpr Float FOOT = MIXER::DOOR + GAP;
constexpr Float FIXED = MIXER::HEAD + 2.0f * (MIXER::DOOR + GAP) + FOOT + GAP;
constexpr Float KEPT = 170.0f, LEAST = 24.0f;
constexpr Float INNER = MIXER::WIDE - 2.0f * MIXER::PAD;
constexpr Float SOLO = 34.0f;

constexpr Float MARK = 26.0f, TICK = 5.0f, HAIR = 1.0f, INK = 16.0f;
constexpr Float SLOT = 34.0f, TRACK = 26.0f;
constexpr Float METER = 68.0f, METERED = 16.0f, CLIP = 9.0f;
constexpr Float HALF = 2.0f;

void put(
  GUI::Handle page, const String &id, GUI::Position at, GUI::Extent size) {
  GUI::set(page, id.c_str(), at);
  GUI::set(page, id.c_str(), size);
}

void scale(GUI::Handle page, const String &id, const Seat &seat) {
  Float above = -::INK;
  for (Whole at = 0; at < std::size(MIXER::MARKS); ++at) {
    const Float share = 1.0f - VIEWS::LEVELS::share(MIXER::MARKS[at]);
    const Float down = seat.zone + MIXER::CAP / ::HALF + seat.run * share;
    const Flag shown = down - above >= ::INK;
    if (shown) above = down;
    const String line = std::format("{}.line.{}", id, at);
    const String mark = std::format("{}.mark.{}", id, at);
    ::put(
      page, line, {::MARK + MIXER::PAD, down},
      {::METER - ::MARK - MIXER::PAD - 2.0f, ::HAIR});
    ::put(page, mark, {MIXER::PAD, down - ::INK / ::HALF}, {::MARK, ::INK});
    GUI::set(page, line.c_str(), GUI::Visibility{shown});
    GUI::set(page, mark.c_str(), GUI::Visibility{shown});
  }
}

void fader(GUI::Handle page, const String &id, const Seat &seat) {
  const Float deep = seat.run + MIXER::CAP;
  ::put(page, id + ".slot", {::SLOT, seat.zone}, {::TRACK, deep});
  const GUI::Position cap =
    GUI::GET::position(page, (id + ".slot.cap").c_str());
  ::put(page, id + ".slot.cap", {0.0f, cap.y}, {::TRACK, MIXER::CAP});
  ::put(
    page, id + ".slot.cap.mark",
    {MIXER::PAD / ::HALF, (MIXER::CAP - ::HAIR) / ::HALF},
    {::TRACK - MIXER::PAD, ::HAIR});
  ::put(
    page, id + ".clip",
    {::METER, seat.zone + MIXER::CAP / ::HALF - ::CLIP - ::HALF},
    {::METERED, ::CLIP});
  GUI::set(
    page, (id + ".meter").c_str(),
    GUI::Position{::METER, seat.zone + MIXER::CAP / ::HALF});
}

}  // namespace

auto SOUND::VIEWS::MIXER::seat(Float deep, Whole most) -> Seat {
  const Float spare = std::max(deep - ::FIXED - CAP - ::KEPT, 0.0f);
  Seat seat = {.deep = deep, .lines = std::min(Whole(spare / LINE), most)};
  seat.pan = HEAD + Float(seat.lines) * LINE + ::GAP / ::HALF;
  seat.doors = seat.pan + DOOR + ::GAP;
  seat.zone = seat.doors + DOOR + ::GAP + ::GAP;
  seat.typed = std::max(deep - ::FOOT, seat.zone + CAP + ::LEAST);
  seat.run = seat.typed - ::GAP / ::HALF - seat.zone - CAP;
  return seat;
}

void SOUND::VIEWS::MIXER::place(
  GUI::Handle page, const String &id, const Seat &seat) {
  ::put(page, id + ".colour", {0.0f, 0.0f}, {WIDE, ::STRIPE});
  ::put(page, id + ".name", {PAD, ::NAMED}, {::INNER, DOOR});
  ::put(page, id + ".pan", {PAD, seat.pan}, {::INNER, DOOR});
  ::put(page, id + ".mute", {PAD, seat.doors}, {DOOR, DOOR});
  ::put(page, id + ".solo", {::SOLO, seat.doors}, {DOOR, DOOR});
  ::put(page, id + ".volume", {PAD, seat.typed}, {::INNER, DOOR});
  ::scale(page, id, seat);
  ::fader(page, id, seat);
}
