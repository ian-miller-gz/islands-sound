// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <format>
#include <span>

#include <common.hpp>
#include <island/gui/gui.hpp>

namespace SOUND::TEXT {

enum : Whole { NAME, TOOLTIP, NOTICE, QUESTION, ROW };
constexpr STRING::Hot KINDS[] = {
  "name", "tooltip", "notice", "question", "row"};
constexpr Whole NONE = ~Whole{0};
constexpr STRING::Hot CATALOGUE = "sound.text";
constexpr STRING::Hot HOLE = "{}";

auto open(STRING::Hot assets) -> Status;

void close();

auto get(const String &key) -> String;

auto fill(const String &key, const Vector<String> &parts) -> String;

auto lay(GUI::Handle page) -> Flag;

auto reword(const String &key, const String &string) -> Flag;

template <typename... Parts>
auto fill(const String &key, const Parts &...parts) -> String {
  return fill(key, Vector<String>{std::format("{}", parts)...});
}

namespace GET {

auto kind(const String &key) -> Whole;

auto keys(Whole kind) -> Vector<String>;

auto authored(const String &key) -> String;

auto sources(const String &shown) -> Vector<String>;

auto strings(std::span<const STRING::Hot> keys) -> Vector<String>;

}  // namespace GET

}  // namespace SOUND::TEXT
