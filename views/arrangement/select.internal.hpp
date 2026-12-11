// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/stroke.hpp>

#include "arrangement.internal.hpp"

namespace SOUND::VIEWS::ARRANGEMENT::MARQUEE {

struct Reach {
  Float west = 0.0f, east = 0.0f, north = 0.0f, south = 0.0f;
};

auto reached(const GUI::SAC::STROKE::Gesture &gesture) -> Reach;

auto caught(const Reach &band, const Box &box) -> Flag;

auto grounded(const GUI::SAC::STROKE::Gesture &gesture) -> Flag;

}  // namespace SOUND::VIEWS::ARRANGEMENT::MARQUEE
