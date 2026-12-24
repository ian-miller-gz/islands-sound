// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <variant>

#include "trace.edit.hpp"

namespace SOUND::VIEWS::TRACE::EDIT::TO {

constexpr STRING::Hot LIST = "trace.edit.to";

struct Aim {
  Whole track = NONE, lane = NONE, kind = NONE, channel = NONE;
  String root;
};

struct Grouped {
  Whole channel = NONE;
  Vector<String> holders;
};

struct Taker {
  String node;
  Whole channel = NONE;
  Flag wired = false, heard = false;
};

using Row = std::variant<Grouped, Taker>;

auto aimed() -> Aim;

auto wires(const Aim &aim, const String &node) -> Vector<Wire>;

auto rows(const Aim &aim) -> Vector<Row>;

auto pressed(const Aim &aim, const Grouped &row) -> String;

auto pressed(const Aim &aim, const Taker &row) -> String;

}  // namespace SOUND::VIEWS::TRACE::EDIT::TO
