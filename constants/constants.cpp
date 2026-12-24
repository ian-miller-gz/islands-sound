// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <format>
#include <functional>
#include <string_view>

#include "constants.hpp"

namespace {
using namespace SOUND;
using CONSTANTS::Constant;

constexpr STRING::Hot PLACE = "{} line {}";
constexpr Float DECADE = 10.0f, STEPS = 200.0f;

auto filed() -> Vector<const Constant *> & {
  static Vector<const Constant *> rows;
  return rows;
}

auto keyed(const Constant *constant) -> std::string_view {
  return constant->key;
}

}  // namespace

SOUND::CONSTANTS::Constant::Constant(
  STRING::Hot key, STRING::Hot name, Float resting, Float least, Float most,
  const std::source_location &at)
    : key(key),
      name(name),
      resting(resting),
      least(least),
      most(most),
      value(resting),
      where(
        std::format(
          ::PLACE, std::filesystem::path(at.file_name()).filename().string(),
          at.line())) {
  Vector<const Constant *> &rows = ::filed();
  rows.insert(
    std::ranges::upper_bound(rows, ::keyed(this), std::less{}, ::keyed), this);
}

auto SOUND::CONSTANTS::roster() -> const Vector<const Constant *> & {
  return ::filed();
}

auto SOUND::CONSTANTS::found(const String &key) -> const Constant * {
  const Vector<const Constant *> &rows = ::filed();
  const auto at = std::ranges::find(rows, std::string_view(key), ::keyed);
  return at == rows.end() ? nullptr : *at;
}

auto SOUND::CONSTANTS::turn(const String &key, Float value) -> Flag {
  const Constant *constant = found(key);
  if (constant == nullptr) return false;
  constant->value = std::clamp(value, constant->least, constant->most);
  return true;
}

void SOUND::CONSTANTS::rest() {
  for (const Constant *constant : ::filed())
    constant->value = constant->resting;
}

auto SOUND::CONSTANTS::grain(const Constant &constant) -> Float {
  const Float step = (constant.most - constant.least) / ::STEPS;
  return std::pow(::DECADE, std::floor(std::log10(step)));
}
