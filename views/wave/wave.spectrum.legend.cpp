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

struct Built {
  Whole born = NONE;
  Flag standing = false;
};

VIEWS::Sided<Stood> stood;
VIEWS::Sided<Built> built;

}  // namespace

void SOUND::VIEWS::WAVE::SHED::legend() {
  const Flag standing = !VIEWS::reborn(::built().born) && ::built().standing;
  if (standing) LEGEND::drop(document());
  ::built() = {};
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
  if (VIEWS::reborn(::built().born)) ::built().standing = false;
  if (now == ::stood() && (::built().standing || !now.shown)) return;
  if (now.shown && !::built().standing) LEGEND::build(page);
  ::built().standing = ::built().standing || now.shown;
  if (::built().standing) LEGEND::show(page, now.shown);
  if (now.shown) LEGEND::lay(page, now.box, now.top, now.floor);
  ::stood() = now;
}
