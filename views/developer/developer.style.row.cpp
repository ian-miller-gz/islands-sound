// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../text.hpp"
#include "developer.panel.hpp"
#include "developer.shade.hpp"
#include "developer.sheet.hpp"
#include "developer.style.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace PANEL = DEVELOPER::PANEL;
using DEVELOPER::Stated;

constexpr STRING::Hot ROW = "developer.key.{}", PLAIN = "swatch";
constexpr STRING::Hot MARKED = "swatchmark";
constexpr STRING::Hot SHEETED = "developer.where.sheet";
constexpr STRING::Hot UNSTATED = "developer.where.unstated";

void inked(const String &cell, const String &style, const Stated &row) {
  const GUI::Handle panel = DEVELOPER::panel();
  const String swatch = cell + ".swatch", value = cell + ".value";
  GFX::Color colour;
  String run;
  if (PANEL::typed(value, run) && DEVELOPER::read(run, colour))
    DEVELOPER::proposed(style, row, run);
  if (GUI::GET::clicked(panel, swatch.c_str()) || DEVELOPER::picked().empty())
    DEVELOPER::picked() = row.key;
  PANEL::write(value, row.value);
  DEVELOPER::read(row.value, colour);
  const Flag marked = DEVELOPER::picked() == row.key;
  const STRING::Hot dress = marked ? ::MARKED : ::PLAIN;
  if (GUI::GET::entry(panel, swatch.c_str()).style != dress)
    GUI::set(panel, swatch.c_str(), GUI::Style{dress});
  GUI::set(panel, swatch.c_str(), colour);
  GUI::set(panel, swatch.c_str(), GUI::Hover{colour});
  GUI::set(panel, swatch.c_str(), GUI::Press{colour});
}

void measured(const String &cell, const String &style, const Stated &row) {
  const String dial = cell + ".dial";
  String run;
  Float value = 0.0f;
  if (PANEL::dragged(dial, row.value, value))
    DEVELOPER::proposed(style, row, DEVELOPER::number(std::max(value, 0.0f)));
  else if (PANEL::typed(dial, run) && DEVELOPER::number(run, value))
    DEVELOPER::proposed(style, row, DEVELOPER::number(value));
  PANEL::write(dial, row.value);
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::picked() -> String & {
  static String key;
  return key;
}

void SOUND::VIEWS::DEVELOPER::proposed(
  const String &style, const Stated &row, const String &value) {
  const SHEET::Line *line = SHEET::style(style);
  if (line == nullptr) return;
  const Flag stated = !line->value(row.key).empty();
  const String before = SHEET::stated(style, row.key);
  PROPOSALS::propose(
    {.what = PROPOSALS::STYLE,
     .dress = SHEET::dress(style),
     .id = style,
     .key = row.key,
     .before = before.empty() ? row.value : before,
     .after = value,
     .where =
       TEXT::fill(stated ? ::SHEETED : ::UNSTATED, line->file, line->number)});
}

void SOUND::VIEWS::DEVELOPER::row(
  Whole at, const String &style, const Stated &row) {
  const GUI::Handle panel = DEVELOPER::panel();
  const String cell = std::format(::ROW, at);
  GFX::Color colour;
  Float number = 0.0f;
  const Flag ink = DEVELOPER::read(row.value, colour);
  const Flag dial = !ink && DEVELOPER::number(row.value, number);
  const auto show = [&](STRING::Hot part, Flag on) {
    GUI::set(panel, (cell + part).c_str(), GUI::Visibility{on});
  };
  show(".name", ink || dial);
  show(".swatch", ink);
  show(".value", ink);
  show(".dial", dial);
  GUI::set(panel, (cell + ".name").c_str(), GUI::Text{row.key});
  if (ink) ::inked(cell, style, row);
  if (dial) ::measured(cell, style, row);
}
