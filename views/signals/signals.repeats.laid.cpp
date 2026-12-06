// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../boards.hpp"
#include "signals.bend.hpp"
#include "signals.plotted.hpp"

namespace {
using namespace SOUND;
namespace SIGNALS = SOUND::VIEWS::SIGNALS;

constexpr STRING::Hot STROKE = "stroke";
constexpr STRING::Hot STEM = "repeat";
constexpr STRING::Hot LINE = "repeats {}";

VIEWS::Sided<VIEWS::Pool> pool;
VIEWS::Sided<Whole> laid;

auto named(Whole row) -> String {
  return std::format("{}.{}.{}", SIGNALS::board(), ::STEM, row);
}

void build(GUI::Handle page, Whole count) {
  for (Whole row = count; row < ::pool().stood; ++row)
    BOARDS::drop(page, ::named(row));
  for (Whole row = ::pool().stood; row < count; ++row) {
    const String id = ::named(row);
    BOARDS::place(page, SIGNALS::board().c_str(), ::STROKE, id, {}, {});
    GUI::set(page, id.c_str(), GUI::Depth{SIGNALS::LAID});
  }
  VIEWS::built(::pool(), count);
}

void bent(
  GUI::Handle page, const String &id, const Vector<SIGNALS::Point> &rows,
  Whole row) {
  const Flag bowing = SIGNALS::closed(rows, row) != NONE;
  GUI::set(page, id.c_str(), GUI::Bend{bowing ? rows[row].bend : 0.0f});
}

}  // namespace

void SOUND::VIEWS::SIGNALS::repeats(GUI::Handle page) {
  const Vector<Point> rows = repeats();
  VIEWS::reborn(::pool());
  const Whole seats = VIEWS::sized(::pool(), rows.size(), window());
  if (seats != ::pool().stood) ::build(page, seats);
  VIEWS::light(::pool(), ::named, rows.size());
  const String skin = dressed(::STEM);
  const Float wide = weight(page);
  for (Whole row = 0; row < rows.size(); ++row) {
    const String id = ::named(row);
    traced(page, id, rows, row);
    ::bent(page, id, rows, row);
    GUI::set(page, id.c_str(), GUI::Style{skin.c_str()});
    GUI::set(page, id.c_str(), GUI::Border{wide});
  }
  ::laid() = rows.size();
}

void SOUND::VIEWS::SIGNALS::repeats(SHELL::Session &session) {
  if (::laid() != 0) session.print(std::format(::LINE, ::laid()));
}

void SOUND::VIEWS::SIGNALS::SHED::repeats() {
  VIEWS::reborn(::pool());
  ::build(document(), 0);
  ::laid() = 0;
}
