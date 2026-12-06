// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <iterator>

#include "wave.peaks.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr STRING::Hot LEAF = "cell";
constexpr Whole MAPS = std::size(WAVE::PREFIXES);
constexpr Float SUNK = WAVE::RAISED - WAVE::HALF;

VIEWS::Sided<VIEWS::Pool> pool;

auto named(Whole at) -> String {
  return std::format("{}.{}.{}", WAVE::NAME, ::LEAF, at);
}

auto styles(Whole map) -> const Vector<String> & {
  static Vector<String> composed[::MAPS];
  Vector<String> &held = composed[map];
  for (Whole step = held.size(); step < SPECTRUM::STEPS; ++step)
    held.push_back(std::format("{}{}", WAVE::PREFIXES[map], step));
  return held;
}

void build(GUI::Handle page, Whole count) {
  const String board = WAVE::board();
  for (Whole at = count; at < ::pool().stood; ++at)
    GUI::NODES::remove(page, ::named(at).c_str());
  for (Whole at = ::pool().stood; at < count; ++at) {
    const String id = ::named(at);
    GUI::NODES::create(page, board.c_str(), WAVE::PANEL, id.c_str());
    GUI::set(page, id.c_str(), GUI::Depth{::SUNK});
  }
  VIEWS::built(::pool(), count);
}

void written(GUI::Handle page, Whole at, const WAVE::Cell &cell) {
  const String id = ::named(at);
  GUI::set(page, id.c_str(), GUI::Style{WAVE::GET::style(cell.step).c_str()});
  GUI::set(page, id.c_str(), GUI::Position{cell.at, cell.top});
  GUI::set(page, id.c_str(), GUI::Extent{cell.run, cell.tall});
}

}  // namespace

auto SOUND::VIEWS::WAVE::GET::style(Whole step) -> const String & {
  return ::styles(std::min(map(), ::MAPS - 1))[step];
}

void SOUND::VIEWS::WAVE::SHED::cells() {
  VIEWS::reborn(::pool());
  ::build(document(), 0);
  SHED::ticks();
}

void SOUND::VIEWS::WAVE::cells(const Laid &laid) {
  const GUI::Handle page = document();
  VIEWS::reborn(::pool());
  const Whole count = laid.cells.size();
  const Whole seats = VIEWS::sized(::pool(), count, Float(WAVE::MOST));
  if (seats != ::pool().stood) ::build(page, seats);
  VIEWS::light(::pool(), ::named, count);
  for (Whole at = 0; at < count; ++at) ::written(page, at, laid.cells[at]);
  ticks();
}
