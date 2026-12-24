// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::FILES {

void raise(STRING::Hot whose, const String &name);

void write(STRING::Hot whose, const String &name, const String &path);

void folder(STRING::Hot whose, const String &name, const String &path);

auto stands() -> Flag;

auto taken(STRING::Hot whose) -> String;

void refused(const String &why);

void lower();

void frame();

}  // namespace SOUND::VIEWS::FILES
