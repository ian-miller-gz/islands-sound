// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../kind.hpp"
#include "trace.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAMED = "name";
constexpr STRING::Hot KIND = "kind";
constexpr STRING::Hot RESTED = "rested";
constexpr STRING::Hot INK = "ink";
constexpr STRING::Hot MUTED = "muted";

void worn(
  GUI::Handle page, const String &cell, STRING::Hot part, STRING::Hot style) {
  GUI::set(page, (cell + "." + part).c_str(), GUI::Style{style});
}

}  // namespace

void SOUND::VIEWS::TRACE::rested(
  GUI::Handle page, const String &cell, Whole kind) {
  const Flag rests = KIND::resting(kind);
  ::worn(page, cell, ::NAMED, rests ? ::RESTED : ::INK);
  ::worn(page, cell, ::KIND, rests ? ::RESTED : ::MUTED);
}
