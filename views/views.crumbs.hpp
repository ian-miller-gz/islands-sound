// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::CRUMBS {

constexpr STRING::Hot APART = " › ";

auto read(Whole region) -> String;

void doors(GUI::Handle page, STRING::Hot strip, Whole region);

void frame();

}  // namespace SOUND::VIEWS::CRUMBS
