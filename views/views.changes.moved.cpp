// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../history.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "views.ask.hpp"
#include "views.changes.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MOVED = "move";
constexpr STRING::Hot REFUSED = "told.changes.refused";
constexpr STRING::Hot KIND = "changes.kind";
constexpr STRING::Hot SAID = "{} from {} to {}";
constexpr STRING::Hot HELD = "told.changes.held";
constexpr STRING::Hot FIGURE = "{:g}";
constexpr STRING::Hot UNREAD = "told.changes.unread";

}  // namespace

auto SOUND::VIEWS::CHANGES::refused(STRING::Hot kind) -> Flag {
  TOLD::say(
    TEXT::fill(::REFUSED, TEXT::get(std::format("{}.{}", ::KIND, kind))));
  return false;
}

void SOUND::VIEWS::CHANGES::filed(const String &kind, Whole from, Whole to) {
  HISTORY::act(::MOVED);
  HISTORY::said(std::format(::SAID, kind, from, to));
}

auto SOUND::VIEWS::CHANGES::lifted(Whole at, Whole frame) -> Whole {
  Vector<Tempo> rows = TRANSPORT::held().tempos;
  std::erase_if(rows, [at](const Tempo &row) { return row.at == at; });
  return SCORE::pulsed(frame, rows);
}

auto SOUND::VIEWS::CHANGES::bounded(Float tempo) -> Float {
  const Float held = std::clamp(tempo, TRANSPORT::SLOWEST, TRANSPORT::FASTEST);
  if (held != tempo) TOLD::say(TEXT::fill(::HELD, std::format(::FIGURE, held)));
  return held;
}

void SOUND::VIEWS::CHANGES::unread(const String &run, STRING::Hot form) {
  TOLD::say(TEXT::fill(::UNREAD, run, TEXT::get(form)));
}
