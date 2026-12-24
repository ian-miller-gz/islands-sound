// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "params.panels.hpp"

namespace SOUND::VIEWS::RACK {

struct Group {
  PLUGIN::PANEL::Panel panel;
  Vector<Whole> rows, runs;
};

void gather(Vector<Group> &groups, const Row &row, Whole at);

}  // namespace SOUND::VIEWS::RACK
