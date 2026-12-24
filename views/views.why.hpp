// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../diagnosis.hpp"

namespace SOUND::VIEWS::WHY {

constexpr STRING::Hot ROW = "menu.why";

void raise(const DIAGNOSIS::Subject &subject);

auto offered(Whole track, Whole lane) -> Flag;

auto played(const String &node) -> Flag;

void frame();

}  // namespace SOUND::VIEWS::WHY
