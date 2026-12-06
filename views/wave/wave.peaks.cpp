// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>

#include "wave.overs.hpp"
#include "wave.peaks.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr STRING::Hot LEAF = "peak";
constexpr Whole LEAST = 1;

VIEWS::Sided<VIEWS::Pool> pool;
VIEWS::Sided<WAVE::Kept> kept;

auto named(Whole at) -> String {
  return std::format("{}.{}.{}", WAVE::NAME, ::LEAF, at);
}

auto column(const Vector<WAVE::Clip> &seated, Float at, Float step)
  -> WAVE::Column {
  const Whole frame = Whole(std::max(at, WAVE::ORIGIN));
  for (const WAVE::Clip &clip : seated) {
    if (frame < clip.at || frame >= clip.at + clip.frames) continue;
    const Whole run =
      std::min(std::max(Whole(step), ::LEAST), clip.at + clip.frames - frame);
    return {Float(frame), Float(run), WAVE::peak(clip, frame - clip.at, run)};
  }
  return {WAVE::ORIGIN, WAVE::ORIGIN, {}};
}

void build(GUI::Handle page, Whole count) {
  const String board = WAVE::board();
  for (Whole at = count; at < ::pool().stood; ++at)
    GUI::NODES::remove(page, ::named(at).c_str());
  for (Whole at = ::pool().stood; at < count; ++at) {
    const String id = ::named(at);
    GUI::NODES::create(page, board.c_str(), WAVE::PANEL, id.c_str());
    WAVE::dressed(page, id, at);
    GUI::set(page, id.c_str(), GUI::Depth{WAVE::RAISED});
  }
  VIEWS::built(::pool(), count);
}

void written(
  GUI::Handle page, Whole at, const WAVE::Column &column, Float deep) {
  const String id = ::named(at);
  WAVE::dressed(page, id, at, column.peak);
  const Float half = deep * WAVE::HALF;
  const Whole level = ::kept().level;
  const Float most = WAVE::shaped(column.peak.most, level);
  const Float rise = (most - WAVE::shaped(column.peak.least, level)) * half;
  GUI::set(page, id.c_str(), GUI::Position{column.at, half - most * half});
  GUI::set(
    page, id.c_str(), GUI::Extent{column.run, std::max(rise, WAVE::HAIR)});
  WAVE::keep(::kept(), at, column);
}

}  // namespace

void SOUND::VIEWS::WAVE::SHED::peaks() {
  VIEWS::reborn(::pool());
  ::build(document(), 0);
  ::kept() = {};
  SHED::rms();
}

void SOUND::VIEWS::WAVE::peaks() {
  const GUI::Handle page = document();
  const Float scale = scaled();
  if (scale <= ORIGIN) return;
  const Float step = COLUMN / scale,
              west = GUI::NGA::GET::pan(page, board().c_str()).x;
  const Whole count = Whole(window() / step) + 1;
  const Vector<Clip> seated = placed();
  Vector<Column> columns;
  for (Whole at = 0; at < count; ++at) {
    const Column one = ::column(seated, west + Float(at) * step, step);
    if (one.run > ORIGIN) columns.push_back(one);
  }
  if (!show().peaks) columns.clear();
  if (VIEWS::reborn(::pool())) ::kept() = {};
  const Whole seats = VIEWS::sized(::pool(), count, window());
  if (seats != ::pool().stood) ::build(page, seats);
  VIEWS::light(::pool(), ::named, columns.size());
  const Float down = deep();
  forget(::kept(), ::pool().stood);
  renew(::kept(), down, level());
  for (Whole at = 0; at < columns.size(); ++at)
    if (!worn(::kept(), at, columns[at]))
      ::written(page, at, columns[at], down);
  rms(show().rms ? columns : Vector<Column>{}, down);
}
