// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::EXPORT {

auto folder() -> String;
void keep(const String &folder);

auto take(const Vector<Flag> &chosen, const String &folder) -> String;

auto running(GUI::Handle page, STRING::Hot note, STRING::Hot cancel) -> Flag;

auto asked() -> Flag;

}  // namespace SOUND::VIEWS::EXPORT
