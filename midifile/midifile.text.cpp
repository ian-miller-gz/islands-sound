// SPDX-License-Identifier: AGPL-3.0-or-later
#include "midifile.internal.hpp"

namespace {
using namespace SOUND::MIDIFILE;

constexpr Whole LONGEST_NAME = 96;
constexpr Whole BLANK = 0x20, RUBOUT = 0x7F;
constexpr Whole TWO = 0xC2, THREE = 0xE0, FOUR = 0xF0, PAST = 0xF5;
constexpr Whole TRAIL = 0x80, TRAILING = 0xC0;
constexpr Whole SIX = 6, LEADING = 0xC0, INNER = 0x3F, CONTROLS = 0xA0;
constexpr STRING::Hot BLANKS = " ";

auto unit(const String &text, Whole at) -> Whole {
  return static_cast<Whole>(static_cast<unsigned char>(text[at]));
}

auto spanned(Whole lead) -> Whole {
  if (lead < TRAIL) return 1;
  if (lead < ::TWO || lead >= ::PAST) return 0;
  if (lead < ::THREE) return 2;
  return lead < ::FOUR ? 3 : 4;
}

auto stride(const String &text, Whole at) -> Whole {
  const Whole span = ::spanned(::unit(text, at));
  if (at + span > text.size()) return 0;
  for (Whole index = 1; index < span; ++index)
    if ((::unit(text, at + index) & ::TRAILING) != ::TRAIL) return 0;
  return span;
}

auto valid(const String &text) -> Flag {
  for (Whole at = 0; at < text.size();) {
    const Whole span = ::stride(text, at);
    if (span == 0) return false;
    at += span;
  }
  return true;
}

auto widened(const String &text) -> String {
  String wide;
  for (Whole at = 0; at < text.size(); ++at) {
    const Whole value = ::unit(text, at);
    if (value < TRAIL) {
      wide += static_cast<Char>(value);
    } else if (value >= ::CONTROLS) {
      wide += static_cast<Char>(::LEADING | (value >> ::SIX));
      wide += static_cast<Char>(::TRAIL | (value & ::INNER));
    }
  }
  return wide;
}

}  // namespace

auto SOUND::MIDIFILE::spelled(const String &text) -> String {
  const String whole = ::valid(text) ? text : ::widened(text);
  String clean;
  for (Whole at = 0; at < whole.size();) {
    const Whole span = ::stride(whole, at);
    if (span == 0 || clean.size() + span > ::LONGEST_NAME) break;
    const Whole value = ::unit(whole, at);
    if (value < ::BLANK || value == ::RUBOUT)
      clean += ::BLANKS;
    else
      clean += whole.substr(at, span);
    at += span;
  }
  const auto first = clean.find_first_not_of(::BLANKS);
  if (first == String::npos) return {};
  return clean.substr(first, clean.find_last_not_of(::BLANKS) - first + 1);
}
