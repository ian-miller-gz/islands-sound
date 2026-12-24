// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include <island/gui/nga.hpp>

#include "mixer.internal.hpp"

namespace {
using namespace SOUND;
namespace MIXER = SOUND::VIEWS::MIXER;

constexpr Float OVER = 1.0f;

VIEWS::Sided<VIEWS::Pool> pool;

auto sight(GUI::Handle page) -> GUI::Extent {
  return GUI::GET::measured(page, MIXER::board().c_str());
}

void stock(GUI::Handle page, Whole count) {
  VIEWS::reborn(::pool());
  const String pinned = MIXER::pinned();
  if (GUI::GET::extent(page, pinned.c_str()).w <= 0.0f) {
    MIXER::build(page, pinned);
    GUI::set(page, pinned.c_str(), GUI::Depth{::OVER});
  }
  for (Whole at = ::pool().stood; at < count; ++at)
    MIXER::build(page, MIXER::named(at));
  if (count > ::pool().stood) VIEWS::built(::pool(), count);
}

void stand(
  GUI::Handle page, const String &id, const MIXER::Strip &strip,
  const MIXER::Seat &seat, Float at) {
  GUI::set(page, id.c_str(), GUI::Position{at, 0.0f});
  GUI::set(page, id.c_str(), GUI::Extent{MIXER::WIDE, seat.deep});
  MIXER::place(page, id, seat);
  MIXER::run(page, id, strip, seat);
}

}  // namespace

auto SOUND::VIEWS::MIXER::board() -> String {
  return std::format("{}.{}", NAME, BOARD);
}

auto SOUND::VIEWS::MIXER::named(Whole at) -> String {
  return std::format("{}.{}", board(), at);
}

auto SOUND::VIEWS::MIXER::pinned() -> String { return board() + ".master"; }

void SOUND::VIEWS::MIXER::frame(GUI::Handle page, const Desk &desk) {
  const GUI::Extent sight = ::sight(page);
  if (sight.w <= 0.0f || sight.h <= 0.0f) return;
  const MIXER::Seat seat = MIXER::seat(sight.h, desk.most);
  scroll(page, desk, west(page));
  const Whole first = Whole(west(page) / STEP), rows = rolled(desk);
  const Whole window = Whole(std::ceil(room(page, desk) / STEP)) + 1;
  const Whole count = first < rows ? std::min(rows - first, window) : 0;
  ::stock(page, count);
  light(::pool(), named, count);
  for (Whole at = 0; at < count; ++at)
    ::stand(
      page, named(at), desk.strips[first + at], seat, Float(first + at) * STEP);
  GUI::set(page, pinned().c_str(), GUI::Visibility{desk.mastered});
  if (desk.mastered)
    ::stand(
      page, pinned(), desk.strips.back(), seat, west(page) + room(page, desk));
  LEVELS::closed(page);
}
