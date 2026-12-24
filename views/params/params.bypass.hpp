// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "params.row.hpp"

namespace SOUND::VIEWS::RACK {

constexpr STRING::Hot HINTED = "bypass.hint";

auto bypass(GUI::Handle page, const String &cell, const Row &row) -> Float;
void toggle(Whole n);
void title(GUI::Handle page);
auto bypassed(const Row &row) -> Flag;
auto bypassed(Whole n) -> Flag;
auto running(Whole n) -> Flag;

}  // namespace SOUND::VIEWS::RACK
