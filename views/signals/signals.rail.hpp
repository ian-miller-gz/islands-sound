// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "signals.internal.hpp"

namespace SOUND::VIEWS::SIGNALS::RAIL {

auto chosen() -> Vector<Whole>;

auto said(Whole value) -> String;

void fit(GUI::Handle page);

}  // namespace SOUND::VIEWS::SIGNALS::RAIL
