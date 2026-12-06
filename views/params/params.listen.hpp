// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "params.internal.hpp"

namespace SOUND::VIEWS::RACK {

constexpr STRING::Hot LISTENED = "params.listen";

auto away(GUI::Handle page) -> Flag;

void noticed(SHELL::Session &session);

void note(const String &said);
void aged(GUI::Handle page);
auto noted() -> const String &;

}  // namespace SOUND::VIEWS::RACK
