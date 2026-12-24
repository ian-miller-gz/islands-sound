// SPDX-License-Identifier: AGPL-3.0-or-later
#include <sstream>

#include "dress.sheet.hpp"

namespace {
using namespace SOUND::DRESS;

constexpr STRING::Hot SHEETS[] = {"styles.gui", "styles.dark.gui"};
constexpr STRING::Hot DOCUMENT = "sound.gui";
constexpr STRING::Hot STYLE = "style";
constexpr STRING::Hot GROUND = "box", ACCENT = "accent", LIT = "selected";
constexpr char JOIN = '=', MARK = '#';

Sheet sheets[std::size(SHEETS)];

void taken(Vector<Row> &rows, const String &style, const String &token) {
  const auto join = token.find(::JOIN);
  if (join == String::npos || token[join + 1] != ::MARK) return;
  Row row;
  row.style = style;
  row.key = token.substr(0, join);
  if (!read(token.substr(join + 1), row.color)) return;
  row.polar = COLOUR::polar(row.color);
  row.role = role(row.style, row.key, row.polar);
  rows.push_back(row);
}

auto taken(Vector<Row> &rows, const String &path) -> Status {
  IO::STREAMS::Input in(path);
  if (!in) return 1;
  String line, kind, style, token;
  while (std::getline(in, line)) {
    std::istringstream fields(line);
    if (!(fields >> kind >> style) || kind != ::STYLE) continue;
    while (fields >> token) ::taken(rows, style, token);
  }
  return 0;
}

auto stated(const Vector<Row> &rows) -> Choice {
  const auto worn = [&](STRING::Hot style, STRING::Hot key) {
    const Whole seat = seated(rows, style, key);
    return seat < rows.size() ? rows[seat].color : GFX::COLORS::WHITE;
  };
  return {worn(::GROUND, FILL), worn(::ACCENT, EDGE), worn(::LIT, FILL)};
}

}  // namespace

auto SOUND::DRESS::open(STRING::Hot assets) -> Status {
  Status refused = 0;
  for (Whole shade = 0; shade < std::size(::SHEETS); ++shade) {
    Sheet &sheet = ::sheets[shade];
    sheet = {};
    refused |= ::taken(sheet.rows, String(assets) + ::SHEETS[shade]);
    refused |= ::taken(sheet.rows, String(assets) + ::DOCUMENT);
    sheet.resting = ::stated(sheet.rows);
  }
  return refused;
}

auto SOUND::DRESS::sheet(GUI::Theme shade) -> const Sheet & {
  return ::sheets[shade];
}

auto SOUND::DRESS::resting(GUI::Theme shade) -> const Choice & {
  return ::sheets[shade].resting;
}

auto SOUND::DRESS::seated(
  const Vector<Row> &rows, const String &style, STRING::Hot key) -> Whole {
  for (Whole seat = 0; seat < rows.size(); ++seat)
    if (rows[seat].style == style && rows[seat].key == key) return seat;
  return rows.size();
}
