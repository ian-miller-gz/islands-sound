// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::CHOOSE {

enum Kind { KEY, METRE, TEMPO, MARKER, LOOP };

struct Place {
  GUI::Position at;
  String door;
};

void raise(Kind kind, Whole at, const Place &place);

void raise(Kind kind, Whole at);

auto standing() -> Flag;

void frame();

}  // namespace SOUND::VIEWS::CHOOSE
