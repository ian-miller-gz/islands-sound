// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.tools.hpp"
#include "wave.rows.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;
namespace RIG = SOUND::VIEWS::RIG;

constexpr STRING::Hot LINE = "stretch {} {}";
constexpr STRING::Hot SHIFTED = "shift {} pitch={} cents={}";
constexpr STRING::Hot DIAL = "{}.{}.{}";
constexpr Whole ROW = 0, PITCH = 1, CENTS = 2;

auto text(GUI::Handle page, Whole row) -> String {
  const String dial = std::format(::DIAL, WAVE::ROWS, row, RIG::DIALLED);
  return GUI::GET::text(page, dial.c_str());
}

}  // namespace

void SOUND::VIEWS::WAVE::rows(SHELL::Session &session) {
  level(session);
  const Whole row = chosen();
  if (row == NONE || !TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  session.print(std::format(::LINE, row, ::text(page, ::ROW)));
  session.print(
    std::format(::SHIFTED, row, ::text(page, ::PITCH), ::text(page, ::CENTS)));
}
