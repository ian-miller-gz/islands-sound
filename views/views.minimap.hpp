// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <format>

#include "../transport.hpp"
#include "views.hpp"

namespace SOUND::VIEWS {

void marked(const String &map, Placed placed);
void marked(SHELL::Session &session, const String &map, Placed placed);

}  // namespace SOUND::VIEWS

namespace SOUND::VIEWS::MINIMAP {

constexpr STRING::Hot MARKS = "mark";
constexpr STRING::Hot HEAD = "head";
constexpr STRING::Hot CLOSE = ".close";

inline auto numbered(const String &map, STRING::Hot kind, Whole at) -> String {
  return std::format("{}.{}.{}.{}", map, MARKS, kind, at);
}

inline auto named(const String &map, STRING::Hot kind) -> String {
  return std::format("{}.{}.{}", map, MARKS, kind);
}

void fly(const String &mark, Flag west, STRING::Hot ink);

void flown(const String &mark, Flag west, Float zoom, const String &name);

void lay(const String &map, Placed placed, const Setting &setting);

}  // namespace SOUND::VIEWS::MINIMAP
