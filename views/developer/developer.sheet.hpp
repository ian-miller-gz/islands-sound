// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>

namespace SOUND::VIEWS::DEVELOPER::SHEET {

struct Line {
  String file;
  Whole number = 0;
  String kind, id, parent;
  Vector<String> stated;
  auto value(const String &key) const -> String;
};

auto read(const String &path, const String &file) -> Vector<Line>;

void open(const String &assets);

auto lists(const String &pattern) -> const Vector<String> &;

auto line(const String &id) -> const Line *;

auto cell(const String &id) -> String;

auto bodies(GUI::Handle page, const String &id) -> Vector<String>;

auto style(const String &name) -> const Line *;

auto stated(const String &name, const String &key) -> String;

auto heirs(const String &name, const String &key) -> Vector<String>;

auto dress(const String &name) -> String;

auto dressed() -> String;

}  // namespace SOUND::VIEWS::DEVELOPER::SHEET
