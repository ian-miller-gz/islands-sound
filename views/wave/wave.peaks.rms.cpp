// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "wave.peaks.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr STRING::Hot LEAF = "rms";
constexpr STRING::Hot INK = "waverms";
constexpr Float HUNG = WAVE::RAISED + WAVE::HALF;
constexpr Float LEAST = 4.0f;

VIEWS::Sided<VIEWS::Pool> pool;
VIEWS::Sided<WAVE::Kept> kept;

auto named(Whole at) -> String {
  return std::format("{}.{}.{}", WAVE::NAME, ::LEAF, at);
}

void build(GUI::Handle page, Whole count) {
  const String board = WAVE::board();
  for (Whole at = count; at < ::pool().stood; ++at)
    GUI::NODES::remove(page, ::named(at).c_str());
  for (Whole at = ::pool().stood; at < count; ++at) {
    const String id = ::named(at);
    GUI::NODES::create(page, board.c_str(), WAVE::PANEL, id.c_str());
    GUI::set(page, id.c_str(), GUI::Style{::INK});
    GUI::set(page, id.c_str(), GUI::Depth{::HUNG});
    GUI::set(page, id.c_str(), GUI::Visibility{false});
  }
  VIEWS::built(::pool(), count);
}

void hide(GUI::Handle page, Whole from, Whole to) {
  for (Whole at = from; at < to; ++at)
    GUI::set(page, ::named(at).c_str(), GUI::Visibility{false});
}

void written(
  GUI::Handle page, Whole at, const WAVE::Column &column, Float deep) {
  const String id = ::named(at);
  const Whole level = ::kept().level;
  const Float half = deep * WAVE::HALF;
  const Float least = WAVE::shaped(column.peak.least, level),
              most = WAVE::shaped(column.peak.most, level),
              root = WAVE::shaped(std::sqrt(column.peak.power), level);
  const Float top = std::min(root, most), bottom = std::max(-root, least);
  const Flag shown = (most - least) * half >= ::LEAST && top > bottom;
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
  GUI::set(page, id.c_str(), GUI::Position{column.at, half - top * half});
  GUI::set(page, id.c_str(), GUI::Extent{column.run, (top - bottom) * half});
  WAVE::keep(::kept(), at, column);
}

}  // namespace

void SOUND::VIEWS::WAVE::SHED::rms() {
  VIEWS::reborn(::pool());
  ::build(document(), 0);
  ::kept() = {};
}

void SOUND::VIEWS::WAVE::rms(const Vector<Column> &columns, Float deep) {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::pool())) ::kept() = {};
  const Whole seats = VIEWS::sized(::pool(), columns.size(), window());
  if (seats != ::pool().stood) ::build(page, seats);
  forget(::kept(), ::pool().stood);
  ::hide(page, columns.size(), ::kept().columns.size());
  forget(::kept(), columns.size());
  renew(::kept(), deep, level());
  for (Whole at = 0; at < columns.size(); ++at)
    if (!worn(::kept(), at, columns[at]))
      ::written(page, at, columns[at], deep);
}
