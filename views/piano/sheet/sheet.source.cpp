// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../piano.spans.hpp"
#include "../piano.staff.hpp"
#include "../piano.tape.hpp"
#include "sheet.ratios.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

constexpr Float ZONE = 40.0f, STILL = 0.0f, FULL = 1.0f;

constexpr Float LEGIBLE = 8.0f;
constexpr Whole AHEAD = 16 * PULSES;

auto sounded(const ROLL::Pip &pip, Whole row) -> SHEET::Sound {
  return {pip.at, pip.length, pip.pitch, row, ROLL::HEADS::banded(pip)};
}

auto closed() -> Whole {
  Whole close = 0;
  for (const ROLL::Span &span : ROLL::spans())
    close = std::max(close, span.closes);
  return std::min(close, ROLL::REACH);
}

auto reached(Whole close) -> Whole {
  const Whole head = ROLL::opened(VIEWS::clock());
  return head < close ? close : (head / ::AHEAD + 1) * ::AHEAD;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::gathered() -> Vector<Sound> {
  Vector<Sound> sounds;
  const Vector<Pip> &pips = ROLL::pips();
  for (Whole row = 0; row < pips.size(); ++row)
    sounds.push_back(::sounded(pips[row], row));
  for (const Pip &pip : repeated()) sounds.push_back(::sounded(pip, NONE));
  return sounds;
}

auto SOUND::VIEWS::ROLL::SHEET::sourced() -> Source {
  const GUI::Handle page = document();
  const String id = board();
  const Float zoom = GUI::NGA::GET::zoom(page, id.c_str()).value;
  const Float over = zoom > ::STILL ? 1.0f / zoom : 1.0f;
  const Whole close = ::closed();
  const Setting &song = TRANSPORT::held();
  return {
    {},
    ROLL::sections(),
    song.keys,
    song.loops,
    song.tempos,
    song.tags,
    !ROLL::GET::pitched(),
    song.looping,
    ROLL::MODE::editing(),
    close,
    ::reached(close),
    ROLL::GET::gathering(),
    ROLL::STAFF::GET::lining(),
    GUI::GET::measured(page, id.c_str()).w * over,
    ::ZONE * over,
    RATIO::EDGE * SPACE * std::min(::FULL, over),
    ROLL::GET::density(),
    std::min(::FULL, ::LEGIBLE * over / SPACE)};
}
