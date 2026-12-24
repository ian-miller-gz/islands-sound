// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "developer.sheet.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::DEVELOPER::SHEET;
using SHEET::Line;

constexpr STRING::Hot PATTERN = "pattern";
constexpr Char DOT = '.';
constexpr STRING::Hot DIGITS = "0123456789";

auto listed(const String &id, Whole &rest) -> const Line * {
  for (Whole dot = id.find(::DOT); dot != String::npos;
       dot = id.find(::DOT, dot + 1)) {
    rest = id.find_first_not_of(::DIGITS, dot + 1);
    const Flag numbered =
      rest != String::npos && rest > dot + 1 && id[rest] == ::DOT;
    const Line *line = SHEET::line(id.substr(0, dot));
    if (numbered && line != nullptr && !line->value(::PATTERN).empty())
      return line;
  }
  return nullptr;
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::SHEET::cell(const String &id) -> String {
  Whole rest = 0;
  if (line(id) != nullptr) return id;
  const Line *list = ::listed(id, rest);
  if (list == nullptr) return id;
  const String pattern = list->value(::PATTERN) + id.substr(rest);
  return line(pattern) == nullptr ? id : pattern;
}

auto SOUND::VIEWS::DEVELOPER::SHEET::bodies(GUI::Handle page, const String &id)
  -> Vector<String> {
  Vector<String> found = {id};
  const String pattern = id.substr(0, id.find(::DOT));
  if (pattern == id) return found;
  for (const String &name : lists(pattern)) {
    const Whole rows = GUI::GET::window(page, name.c_str());
    for (Whole row = 0; row < rows; ++row)
      found.push_back(
        std::format("{}.{}{}", name, row, id.substr(pattern.size())));
  }
  return found;
}
