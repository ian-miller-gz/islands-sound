// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "../../text.hpp"
#include "rig.hpp"
#include "rig.typed.hpp"

namespace {
using namespace SOUND;

constexpr char COMMA = ',';
constexpr char POINT = '.';
constexpr STRING::Hot BLANKS = " \t";
constexpr STRING::Hot UNREAD = "told.typed.unread";
constexpr STRING::Hot HELD = "told.typed.held";

auto worded(
  const AUDIO::PLUGIN::Control &published, const String &run, Float &value)
  -> Flag {
  if (published.steps == 0 || published.labels.size() != published.steps + 1)
    return false;
  for (Whole step = 0; step < published.labels.size(); ++step) {
    if (published.labels[step] != run) continue;
    value = VIEWS::RIG::valued(published, step);
    return true;
  }
  return false;
}

auto trimmed(const String &text) -> String {
  const auto first = text.find_first_not_of(::BLANKS);
  if (first == String::npos) return {};
  return text.substr(first, text.find_last_not_of(::BLANKS) - first + 1);
}

auto pointed(String text) -> String {
  if (text.find(::POINT) == String::npos)
    std::ranges::replace(text, ::COMMA, ::POINT);
  return text;
}

auto numbered(
  const AUDIO::PLUGIN::Control &published, const String &run, Float &value)
  -> Flag {
  const String text = ::pointed(run);
  char *end = nullptr;
  const Float number = std::strtof(text.c_str(), &end);
  if (end == text.c_str() || !std::isfinite(number)) return false;
  const String suffix = ::trimmed(String(end));
  Float scaled = 0.0f;
  if (!VIEWS::RIG::suffixed(published, number, suffix, scaled)) return false;
  value = scaled;
  return std::isfinite(value);
}

auto settled(const AUDIO::PLUGIN::Control &published, Float value) -> Float {
  if (published.most <= published.least) return value;
  return std::clamp(value, published.least, published.most);
}

}  // namespace

auto SOUND::VIEWS::RIG::reading(
  const AUDIO::PLUGIN::Control &published, const String &run) -> Reading {
  const String text = ::trimmed(run);
  Float value = 0.0f;
  if (!::worded(published, text, value) && !::numbered(published, text, value))
    return {};
  const Float settled = ::settled(published, value);
  return {.read = true, .value = settled, .held = settled != value};
}

auto SOUND::VIEWS::RIG::refused(
  const AUDIO::PLUGIN::Control &published, const String &run,
  const Reading &reading) -> String {
  if (!reading.read) return TEXT::fill(::UNREAD, ::trimmed(run));
  if (!reading.held) return {};
  return TEXT::fill(::HELD, worded(published, reading.value));
}
