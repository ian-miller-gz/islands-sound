// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "developer.sheet.hpp"

namespace {
using namespace SOUND;
using VIEWS::DEVELOPER::SHEET::Line;

constexpr Char GAP = ' ', QUOTE = '"', JOIN = '=', NOTE = '#';
constexpr STRING::Hot STYLE = "style", BASED = "style=";
constexpr Whole NAMED = 2;

auto split(const String &line) -> Vector<String> {
  Vector<String> fields(1);
  Flag quoted = false;
  for (const Char glyph : line) {
    if (glyph == ::QUOTE)
      quoted = !quoted;
    else if (glyph == ::GAP && !quoted)
      fields.emplace_back();
    else
      fields.back() += glyph;
  }
  std::erase(fields, String());
  return fields;
}

auto parsed(const Vector<String> &fields) -> Line {
  Line line;
  line.kind = fields[0];
  line.id = fields[1];
  for (Whole at = ::NAMED; at < fields.size(); ++at) {
    const Flag based = line.kind == ::STYLE && fields[at].starts_with(::BASED);
    if (based)
      line.parent = fields[at].substr(String(::BASED).size());
    else
      line.stated.push_back(fields[at]);
  }
  return line;
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::SHEET::Line::value(const String &key) const
  -> String {
  String found;
  for (const String &each : stated)
    if (each.starts_with(key + ::JOIN)) found = each.substr(key.size() + 1);
  return found;
}

auto SOUND::VIEWS::DEVELOPER::SHEET::read(
  const String &path, const String &file) -> Vector<Line> {
  Vector<Line> lines;
  IO::STREAMS::Input in(path);
  String text;
  for (Whole number = 1; std::getline(in, text); ++number) {
    const Vector<String> fields = ::split(STRING::trim(text));
    if (fields.size() < ::NAMED || fields[0][0] == ::NOTE) continue;
    Line line = ::parsed(fields);
    line.file = file;
    line.number = number;
    lines.push_back(std::move(line));
  }
  return lines;
}

auto SOUND::VIEWS::DEVELOPER::SHEET::stated(
  const String &name, const String &key) -> String {
  const Line *line = style(name);
  while (line != nullptr) {
    if (const String value = line->value(key); !value.empty()) return value;
    line = line->parent == line->id ? nullptr : style(line->parent);
  }
  return {};
}
