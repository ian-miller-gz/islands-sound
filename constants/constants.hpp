// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <source_location>

#include <common.hpp>

namespace SOUND::CONSTANTS {

struct Constant {
  Constant(
    STRING::Hot key, STRING::Hot name, Float resting, Float least, Float most,
    const std::source_location &at = std::source_location::current());
  Constant(const Constant &) = delete;
  auto operator=(const Constant &) -> Constant & = delete;
  operator Float() const { return value; }

  STRING::Hot key = "", name = "";
  Float resting = 0.0f, least = 0.0f, most = 0.0f;
  mutable Float value = 0.0f;
  String where;
};

auto roster() -> const Vector<const Constant *> &;

auto found(const String &key) -> const Constant *;

auto turn(const String &key, Float value) -> Flag;

void rest();

auto grain(const Constant &constant) -> Float;

}  // namespace SOUND::CONSTANTS
