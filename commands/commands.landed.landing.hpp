// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../control.hpp"

namespace SOUND::COMMANDS::LANDED {

using Lanes = Vector<Vector<Float>>;

struct Landing {
  CONTROL::Arm on;
  Whole at = 0, from = 0;
  Lanes lanes;
};

auto signalled(const Lanes &lanes) -> Flag;

auto onto(Vector<Landing> &landings, const CONTROL::Arm &on, Whole at)
  -> Landing &;

void summed(Landing &into, const Lanes &from, Whole before);

}  // namespace SOUND::COMMANDS::LANDED
