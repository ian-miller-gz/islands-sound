// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "params.internal.hpp"

namespace SOUND::VIEWS::RACK {

auto paced(const Row &row) -> Flag;
auto spoken(const AUDIO::PLUGIN::Control &published) -> String;
void pace(GUI::Handle page, const String &cell, const Standing &standing);
void follows(GUI::Handle page, const String &cell, const Row &row);

}  // namespace SOUND::VIEWS::RACK
