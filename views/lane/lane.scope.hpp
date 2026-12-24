// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "lane.face.hpp"

namespace SOUND::VIEWS::LANE {

void pin(const Face &one, Whole clip);

void scope(Face &one, Whole clip);

void unscope(Face &one);

void settle();

auto scoped(const Face &one) -> Whole;

void unpin();

void unpin(const Face &one);

auto visited(const Face &one) -> Flag;

}  // namespace SOUND::VIEWS::LANE
