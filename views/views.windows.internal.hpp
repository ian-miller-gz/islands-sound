// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common/fields.hpp>
#include <island/gui/nga.hpp>

#include "views.windows.hpp"

namespace SOUND::VIEWS::WINDOWS {

void dress(GUI::Handle page);

void lay();

auto dressed() -> Flag &;

auto revived() -> Flag;

auto fresh() -> Flag &;

auto stood() -> FIELDS::Map &;

struct Seen {
  String board;
  GUI::NGA::Zoom zoom;
  GUI::NGA::Pan pan;
};

struct Carried {
  Whole row = NONE;
  Whole slot = 0;
  Vector<Seen> boards;
  FIELDS::Map facts;
};

auto lift(Whole region) -> Carried;

void land(const Carried &moved);

auto tended() -> Flag;

}  // namespace SOUND::VIEWS::WINDOWS
