// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../boards.hpp"
#include "piano.pips.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

constexpr STRING::Hot STEM = "repeat";
constexpr STRING::Hot PANEL = "panel";
constexpr STRING::Hot DRESS = "repeat";
constexpr STRING::Hot LINE = "repeats {}";

VIEWS::Sided<VIEWS::Pool> pool;
VIEWS::Sided<Vector<ROLL::Box>> laid;

auto named(Whole at) -> String {
  return std::format("{}.{}.{}", ROLL::board(), ::STEM, at);
}

void build(GUI::Handle page, Whole count) {
  const String board = ROLL::board();
  for (Whole at = count; at < ::pool().stood; ++at)
    BOARDS::drop(page, ::named(at));
  for (Whole at = ::pool().stood; at < count; ++at) {
    const String id = ::named(at);
    BOARDS::place(page, board.c_str(), ::PANEL, id, {}, {});
    GUI::set(page, id.c_str(), GUI::Style{::DRESS});
    GUI::set(page, id.c_str(), GUI::Depth{ROLL::GHOST});
  }
  VIEWS::built(::pool(), count);
}

}  // namespace

void SOUND::VIEWS::ROLL::repeats(GUI::Handle page) {
  const Flag again = VIEWS::reborn(::pool());
  Vector<Box> boxes;
  for (const Pip &pip : repeats()) boxes.push_back(shaded(pip));
  if (!again && boxes == ::laid()) return;
  const Whole seats = VIEWS::sized(::pool(), boxes.size(), window().w);
  if (again || seats != ::pool().stood) ::build(page, seats);
  VIEWS::light(::pool(), ::named, boxes.size());
  for (Whole at = 0; at < boxes.size(); ++at) {
    const String id = ::named(at);
    GUI::set(page, id.c_str(), boxes[at].at);
    GUI::set(page, id.c_str(), boxes[at].size);
  }
  ::laid() = boxes;
}

void SOUND::VIEWS::ROLL::shadows(GUI::Handle page) {
  ghosts(page);
  repeats(page);
}

void SOUND::VIEWS::ROLL::repeats(SHELL::Session &session) {
  if (!::laid().empty()) session.print(std::format(::LINE, ::laid().size()));
}

void SOUND::VIEWS::ROLL::SHED::repeats() {
  const GUI::Handle page = document();
  if (!VIEWS::reborn(::pool())) ::build(page, 0);
  ::laid().clear();
}
