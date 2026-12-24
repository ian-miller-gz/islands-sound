// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.pull.hpp"
#include "arrangement.internal.hpp"
#include "bands.internal.hpp"
#include "grips.internal.hpp"
#include "ruler.internal.hpp"
#include "sketch.fades.hpp"
#include "stroke.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;
using VIEWS::ARRANGEMENT::Carry;

constexpr Float ROOM = 4.0f;

auto grip() -> Whole {
  return VIEWS::ARRANGEMENT::framed(
    VIEWS::ARRANGEMENT::GRIP / VIEWS::ARRANGEMENT::scaled());
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::gripped(Whole frames) -> Flag {
  return across(frames) * scaled() >= GRIP * ::ROOM;
}

auto SOUND::VIEWS::ARRANGEMENT::gutter(Float across) -> Flag {
  return (across - AXIS::west(axis())) * scaled() < GUTTER;
}

auto SOUND::VIEWS::ARRANGEMENT::boxed(Float across, Float down) -> Whole {
  const Row seat = row(down);
  if (seat.track == NONE) return NONE;
  if (gutter(across)) return NONE;
  if (shelved(down)) return NONE;
  const Whole at = framed(across);
  const Vector<Box> &laid = boxes();
  Whole near = NONE;
  for (Whole index = 0; index < laid.size(); ++index) {
    const Box &box = laid[index];
    if (box.track != seat.track || box.lane != seat.lane) continue;
    if (at >= box.at && at < box.at + box.frames) return index;
    if (
      near == NONE && at + ::grip() >= box.at &&
      at <= box.at + box.frames + ::grip())
      near = index;
  }
  return near;
}

auto SOUND::VIEWS::ARRANGEMENT::gripped(
  const GUI::SAC::STROKE::Gesture &gesture) -> Flag {
  return claimed(gesture).row != NONE;
}

auto SOUND::VIEWS::ARRANGEMENT::handed(const Box &box)
  -> const SOUND::ARRANGEMENT::TRACK::LANE::Clip * {
  return PULL::lent({box.track, box.lane}, box.placement);
}

auto SOUND::VIEWS::ARRANGEMENT::heard(const Box &box)
  -> SOUND::ARRANGEMENT::TRACK::LANE::Clip {
  const auto *held = handed(box);
  if (held == nullptr) return clip(box, box);
  SOUND::ARRANGEMENT::TRACK::LANE::Clip now = *held;
  now.from = box.from;
  now.frames = box.frames;
  return now;
}

auto SOUND::VIEWS::ARRANGEMENT::drawn() -> Vector<Box> {
  Vector<Box> stand = boxes();
  for (Box &box : stand)
    if (const auto *held = handed(box); held != nullptr) {
      box.from = held->from;
      box.frames = held->frames;
    }
  const GUI::SAC::STROKE::Gesture gesture = VIEWS::ARRANGEMENT::stroke();
  if (!gesture.standing || !gesture.dragged) return stand;
  const Claim claim = claimed(gesture);
  if (claim.row >= stand.size()) return stand;
  if (claim.end != NONE)
    stand[claim.row] = landing(claim, gesture, snapping());
  else
    for (const Carry &carry : travelled(claim, gesture, snapping()))
      stand[carry.row] = carry.cut;
  return stand;
}

auto SOUND::VIEWS::ARRANGEMENT::carrying() -> Whole {
  const GUI::SAC::STROKE::Gesture gesture = stroke();
  if (!gesture.standing || !gesture.dragged) return NONE;
  const Claim claim = claimed(gesture);
  if (claim.row == NONE || claim.end != NONE) return NONE;
  const Whole band = landing(claim, gesture, snapping()).band;
  return band == boxes()[claim.row].band ? NONE : band;
}
