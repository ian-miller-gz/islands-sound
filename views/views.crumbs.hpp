// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::CRUMBS {

constexpr STRING::Hot APART = " › ";

auto parts(Whole region) -> Vector<String>;

auto read(Whole region) -> String;

void doors(
  GUI::Handle page, STRING::Hot strip, const Vector<String> &parts,
  Whole region);

void frame();

}  // namespace SOUND::VIEWS::CRUMBS
