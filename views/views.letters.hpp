// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::LETTERS {

constexpr Float ADVANCE = 0.6f;

auto cropped(const String &text, Float wide, Float letter) -> String;

auto run(GUI::Handle page, STRING::Hot id) -> Float;

auto fit(GUI::Handle page, STRING::Hot id, const String &whole) -> String;
auto path(GUI::Handle page, STRING::Hot id, const String &whole) -> String;
auto fits(GUI::Handle page, STRING::Hot id, const String &whole) -> Flag;

}  // namespace SOUND::VIEWS::LETTERS
