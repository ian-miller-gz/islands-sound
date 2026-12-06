// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include <island/gui/nga.hpp>

#include "wave.overs.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

struct Stood {
  Vector<WAVE::Clip> clips;
  Vector<Flag> ready;
  Float tier = 0.0f, deep = 0.0f;
  WAVE::Span span;
  SPECTRUM::Settings settings;
  Whole map = 0, generation = NONE;
  Flag cells = false;
};

VIEWS::Sided<Stood> stood;
VIEWS::Sided<WAVE::Laid> laid;

auto wanted() -> Stood {
  const Flag cells = WAVE::show().cells;
  Stood now{
    .clips = cells ? WAVE::placed() : Vector<WAVE::Clip>{},
    .tier = std::floor(std::log(WAVE::scaled()) / std::log(WAVE::BASE)),
    .deep = WAVE::deep(),
    .settings = WAVE::settings(),
    .map = WAVE::map(),
    .generation = GUI::GET::generation(VIEWS::document()),
    .cells = cells};
  for (const WAVE::Clip &clip : now.clips)
    now.ready.push_back(WAVE::ready(clip));
  return now;
}

auto moved(const Stood &now) -> Flag {
  const Stood &was = ::stood();
  if (!now.cells && !was.cells) return false;
  const Float west =
    GUI::NGA::GET::pan(VIEWS::document(), WAVE::board().c_str()).x;
  return now.cells != was.cells || now.tier != was.tier ||
         now.deep != was.deep || now.generation != was.generation ||
         !WAVE::same(now.settings, was.settings) || now.map != was.map ||
         now.ready != was.ready ||
         !std::ranges::equal(
           now.clips, was.clips,
           [](const WAVE::Clip &one, const WAVE::Clip &other) -> Flag {
             return WAVE::same(one, other);
           }) ||
         west < was.span.west || west + WAVE::window() > was.span.east;
}

auto hold(const Stood &now) -> Flag {
  const Stood &was = ::stood();
  const Flag held = now.cells && was.cells &&
                    now.clips.size() == was.clips.size() &&
                    std::ranges::contains(now.ready, false) &&
                    !std::ranges::contains(was.ready, false);
  if (held) ::laid().ready = now.ready;
  return held;
}

void lay(Stood &&now) {
  const Float seen = WAVE::window(),
              west =
                GUI::NGA::GET::pan(VIEWS::document(), WAVE::board().c_str()).x;
  now.span = {
    west - seen * WAVE::MARGIN, west + seen * (WAVE::FULL + WAVE::MARGIN),
    WAVE::CELL / std::pow(WAVE::BASE, now.tier)};
  ::laid() =
    now.cells ? WAVE::laid(now.clips, now.span, now.deep) : WAVE::Laid{};
  ::laid().ready = now.ready;
  WAVE::cells(::laid());
  ::stood() = std::move(now);
}

}  // namespace

void SOUND::VIEWS::WAVE::SHED::spectrum() {
  SHED::cells();
  ::stood() = {};
  ::laid() = {};
}

void SOUND::VIEWS::WAVE::spectrum() {
  if (scaled() <= ORIGIN) return;
  Stood now = ::wanted();
  if (::moved(now) && !::hold(now)) ::lay(std::move(now));
}

auto SOUND::VIEWS::WAVE::GET::laid() -> const Laid & { return ::laid(); }
