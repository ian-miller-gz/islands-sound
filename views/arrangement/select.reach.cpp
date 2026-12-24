// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "arrangement.internal.hpp"
#include "bands.internal.hpp"
#include "select.internal.hpp"

auto SOUND::VIEWS::ARRANGEMENT::MARQUEE::reached(
  const GUI::SAC::STROKE::Gesture &gesture) -> Reach {
  return {
    std::min(gesture.from.at.x, gesture.to.at.x),
    std::max(gesture.from.at.x, gesture.to.at.x),
    std::min(gesture.from.at.y, gesture.to.at.y),
    std::max(gesture.from.at.y, gesture.to.at.y)};
}

auto SOUND::VIEWS::ARRANGEMENT::MARQUEE::caught(
  const Reach &band, const Box &box) -> Flag {
  const Float west = VIEWS::ARRANGEMENT::across(box.at);
  const Float east = west + VIEWS::ARRANGEMENT::across(box.frames);
  const Float north = VIEWS::ARRANGEMENT::inlay(box.band);
  const Float south = north + VIEWS::ARRANGEMENT::inlaid(box.band);
  return west < band.east && east > band.west && north < band.south &&
         south > band.north;
}

auto SOUND::VIEWS::ARRANGEMENT::MARQUEE::grounded(
  const GUI::SAC::STROKE::Gesture &gesture) -> Flag {
  return !VIEWS::ARRANGEMENT::gutter(gesture.from.at.x) &&
         !VIEWS::ARRANGEMENT::shelved(gesture.from.at.y) &&
         VIEWS::ARRANGEMENT::boxed(gesture.from.at.x, gesture.from.at.y) ==
           NONE;
}
