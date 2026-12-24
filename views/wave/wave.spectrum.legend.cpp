// SPDX-License-Identifier: AGPL-3.0-or-later
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

struct Stood {
  Float top = 0.0f, floor = 0.0f;
  GUI::Extent box;
  Whole map = NONE;
  Flag shown = false;
  auto operator==(const Stood &) const -> Flag = default;
};

VIEWS::Sided<Stood> stood;
VIEWS::Sided<VIEWS::Pool> pool;

}  // namespace

void SOUND::VIEWS::WAVE::SHED::legend() {
  VIEWS::reborn(::pool());
  if (::pool().stood != 0) LEGEND::drop(document());
  VIEWS::built(::pool(), 0);
  ::stood() = {};
}

void SOUND::VIEWS::WAVE::legend() {
  const GUI::Handle page = document();
  const SPECTRUM::Settings settings = WAVE::settings();
  const Stood now{
    .top = ORIGIN - settings.gain,
    .floor = ORIGIN - settings.gain - settings.range,
    .box = GUI::GET::measured(page, board().c_str()),
    .map = map(),
    .shown = show().cells};
  VIEWS::reborn(::pool());
  if (now == ::stood() && (::pool().stood != 0 || !now.shown)) return;
  if (now.shown && VIEWS::absent(::pool())) LEGEND::build(page);
  if (::pool().stood != 0) LEGEND::show(page, now.shown);
  if (now.shown) LEGEND::lay(page, now.box, now.top, now.floor);
  ::stood() = now;
}
