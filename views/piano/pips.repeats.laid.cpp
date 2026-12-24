// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "piano.handed.hpp"
#include "piano.modes.hpp"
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

struct Ground {
  Whole turn = NONE;
  Float x = 0.0f, y = 0.0f, wide = 0.0f, deep = 0.0f;
  auto operator==(const Ground &) const -> Bool = default;
};
VIEWS::Sided<Ground> ground;

auto grounded() -> Ground {
  const GUI::NGA::Pan pan =
    GUI::NGA::GET::pan(VIEWS::document(), ROLL::board().c_str());
  const GUI::Extent seen = ROLL::window();
  return {ROLL::GET::turn(), pan.x, pan.y, seen.w, seen.h};
}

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
  const ::Ground now = ::grounded();
  const Flag stood = std::exchange(::ground(), now) == now;
  if (!again && stood && !HANDS::handled()) return;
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
  if (papered()) {
    SHED::ghosts();
    return SHED::repeats();
  }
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
  ::ground() = {};
}
