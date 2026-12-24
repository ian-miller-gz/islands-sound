// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::DEVELOPER {

struct Stated {
  String key, value;
};

auto picked() -> String &;

void proposed(const String &style, const Stated &row, const String &value);

void row(Whole at, const String &style, const Stated &stated);

}  // namespace SOUND::VIEWS::DEVELOPER
