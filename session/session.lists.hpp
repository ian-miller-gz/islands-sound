// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common/fields.hpp>

namespace SOUND::SESSION::LISTS {

auto joined(const Vector<String> &list, char apart) -> String;

auto split(const String &text, char apart) -> Vector<String>;

auto read(const FIELDS::Map &row, STRING::Hot field, char apart)
  -> Vector<String>;

void keep(
  const String &key, STRING::Hot field, const Vector<String> &list, char apart);
auto kept(const String &key, STRING::Hot field, char apart) -> Vector<String>;

}  // namespace SOUND::SESSION::LISTS
