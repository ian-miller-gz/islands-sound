// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.lists.hpp"

#include <algorithm>

#include "session.doors.hpp"

auto SOUND::SESSION::LISTS::joined(const Vector<String> &list, char apart)
  -> String {
  String text;
  for (const String &entry : list)
    text += (text.empty() ? String() : String(1, apart)) + entry;
  return text;
}

auto SOUND::SESSION::LISTS::split(const String &text, char apart)
  -> Vector<String> {
  Vector<String> list;
  for (Whole from = 0; from < text.size();) {
    const Whole at = std::min(text.find(apart, from), text.size());
    if (at > from) list.push_back(text.substr(from, at - from));
    from = at + 1;
  }
  return list;
}

auto SOUND::SESSION::LISTS::read(
  const FIELDS::Map &row, STRING::Hot field, char apart) -> Vector<String> {
  const auto at = row.find(field);
  if (at == row.end()) return {};
  const String *text = std::get_if<String>(&at->second);
  return text == nullptr ? Vector<String>{} : split(*text, apart);
}

void SOUND::SESSION::LISTS::keep(
  const String &key, STRING::Hot field, const Vector<String> &list,
  char apart) {
  settle(key, FIELDS::Map{{field, FIELDS::Value{joined(list, apart)}}});
}

auto SOUND::SESSION::LISTS::kept(
  const String &key, STRING::Hot field, char apart) -> Vector<String> {
  FIELDS::Map row;
  return settled(key, row) ? read(row, field, apart) : Vector<String>{};
}
