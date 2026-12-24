// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS {

auto registry() -> Vector<View> &;

auto sheet() -> GUI::Handle &;

auto chosen() -> Whole &;
auto standings() -> Vector<Flag> &;

constexpr STRING::Hot MARK = "selected";
constexpr STRING::Hot PLAIN = "icon";

constexpr STRING::Hot BAR = "column.grip";

void show();

}  // namespace SOUND::VIEWS
