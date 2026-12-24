// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.view.hpp"

namespace SOUND::VIEWS::LANE {

void faces(SHELL::Session &session);

void keep(FIELDS::Map &face);

void restore(const FIELDS::Map &face);

}  // namespace SOUND::VIEWS::LANE
