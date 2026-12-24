// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>

#include "developer.sheet.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::DEVELOPER::SHEET;
using SHEET::Line;

constexpr STRING::Hot LAYOUT = "sound.gui";
constexpr STRING::Hot SHARED = "assets/";
constexpr STRING::Hot SHEETS[][2] = {
  {"islands.gui", "styles.gui"}, {"islands.dark.gui", "styles.dark.gui"}};
constexpr STRING::Hot DRESSES[] = {"light", "dark"};
constexpr STRING::Hot STYLE = "style", PATTERN = "pattern", KIT = "islands.";

Map<String, Line> controls;
Map<String, Vector<String>> rows;
Map<String, Line> styles[std::size(DRESSES)];

auto worn() -> Whole { return GUI::GET::theme() == GUI::DARK ? 1 : 0; }

void defined(Whole dress, const Vector<Line> &lines) {
  for (const Line &line : lines)
    if (line.kind == ::STYLE) ::styles[dress][line.id] = line;
}

auto engine(const Line &line) -> Flag { return line.file.starts_with(::KIT); }

auto inherits(const String &name, const String &from, const String &key)
  -> Flag {
  const Line *line = SHEET::style(name), *source = SHEET::style(from);
  if (source == nullptr || (::engine(*line) && !::engine(*source)))
    return false;
  while (line != nullptr && line->id != from) {
    if (!line->value(key).empty() || line->parent == line->id) return false;
    line = SHEET::style(line->parent);
  }
  return line != nullptr;
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::SHEET::open(const String &assets) {
  ::controls.clear();
  ::rows.clear();
  const Vector<Line> layout = read(assets + ::LAYOUT, ::LAYOUT);
  for (const Line &line : layout) {
    if (line.kind == ::STYLE) continue;
    ::controls[line.id] = line;
    if (const String pattern = line.value(::PATTERN); !pattern.empty())
      ::rows[pattern].push_back(line.id);
  }
  for (Whole dress = 0; dress < std::size(::DRESSES); ++dress) {
    const auto &[engine, own] = ::SHEETS[dress];
    ::styles[dress].clear();
    ::defined(dress, read(String(::SHARED) + engine, engine));
    ::defined(dress, read(assets + own, own));
    ::defined(dress, layout);
  }
}

auto SOUND::VIEWS::DEVELOPER::SHEET::lists(const String &pattern)
  -> const Vector<String> & {
  static const Vector<String> none;
  const auto found = ::rows.find(pattern);
  return found == ::rows.end() ? none : found->second;
}

auto SOUND::VIEWS::DEVELOPER::SHEET::line(const String &id) -> const Line * {
  const auto found = ::controls.find(id);
  return found == ::controls.end() ? nullptr : &found->second;
}

auto SOUND::VIEWS::DEVELOPER::SHEET::style(const String &name) -> const Line * {
  const Map<String, Line> &defined = ::styles[::worn()];
  const auto found = defined.find(name);
  return found == defined.end() ? nullptr : &found->second;
}

auto SOUND::VIEWS::DEVELOPER::SHEET::heirs(
  const String &name, const String &key) -> Vector<String> {
  Vector<String> found = {name};
  for (const auto &[heir, line] : ::styles[::worn()])
    if (heir != name && ::inherits(heir, name, key)) found.push_back(heir);
  return found;
}

auto SOUND::VIEWS::DEVELOPER::SHEET::dress(const String &name) -> String {
  const Line *line = style(name);
  return line == nullptr || line->file == ::LAYOUT ? String() : dressed();
}

auto SOUND::VIEWS::DEVELOPER::SHEET::dressed() -> String {
  return ::DRESSES[::worn()];
}
