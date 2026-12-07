// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <iterator>

#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../../text.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr STRING::Hot LEGEND = "wavelegend", LABEL = "wavehz", INK = "muted";
constexpr STRING::Hot NUMBER = "{:g}", UNIT = "wavelegend.unit";
constexpr Whole ENDS = 3, COUNT = SPECTRUM::STEPS + ENDS;
constexpr Float WIDE = 32.0f, TALL = 14.0f, RAISED = 3.0f;

auto named(Whole at) -> String { return std::format("{}.{}", ::LEGEND, at); }

void steps(GUI::Handle page, const GUI::Extent &box) {
  const Float wide = GUI::GET::extent(page, ::LEGEND).w;
  const Float tall = box.h / Float(SPECTRUM::STEPS);
  for (Whole step = 0; step < SPECTRUM::STEPS; ++step) {
    const String id = ::named(step);
    GUI::set(page, id.c_str(), GUI::Style{WAVE::GET::style(step).c_str()});
    GUI::set(
      page, id.c_str(),
      GUI::Position{box.w - wide, box.h - Float(step + 1) * tall});
    GUI::set(page, id.c_str(), GUI::Extent{wide, tall});
  }
}

void ends(GUI::Handle page, const GUI::Extent &box, Float top, Float floor) {
  const Float west = box.w - GUI::GET::extent(page, ::LEGEND).w - ::WIDE;
  const Float tops[] = {
    WAVE::ORIGIN, box.h - ::TALL, (box.h - ::TALL) * WAVE::HALF};
  const String said[] = {
    std::format(::NUMBER, top), std::format(::NUMBER, floor),
    TEXT::get(::UNIT)};
  static_assert(std::size(tops) == ::ENDS);
  for (Whole end = 0; end < ::ENDS; ++end) {
    const String id = ::named(SPECTRUM::STEPS + end);
    GUI::set(page, id.c_str(), GUI::Position{west, tops[end]});
    GUI::set(page, id.c_str(), GUI::Extent{::WIDE, ::TALL});
    GUI::set(page, id.c_str(), GUI::Text{said[end]});
  }
}

}  // namespace

void SOUND::VIEWS::WAVE::LEGEND::build(GUI::Handle page) {
  for (Whole at = 0; at < ::COUNT; ++at) {
    const String id = ::named(at);
    const Flag step = at < SPECTRUM::STEPS;
    BOARDS::place(
      page, WAVE::board().c_str(), step ? WAVE::PANEL : WAVE::LABEL, id, {},
      {});
    GUI::set(page, id.c_str(), GUI::Depth{::RAISED});
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
    if (!step) GUI::set(page, id.c_str(), GUI::Style{::INK});
    if (!step)
      GUI::set(page, id.c_str(), GUI::Size{GUI::GET::size(page, ::LABEL)});
  }
}

void SOUND::VIEWS::WAVE::LEGEND::show(GUI::Handle page, Flag shown) {
  for (Whole at = 0; at < ::COUNT; ++at)
    GUI::set(page, ::named(at).c_str(), GUI::Visibility{shown});
}

void SOUND::VIEWS::WAVE::LEGEND::lay(
  GUI::Handle page, const GUI::Extent &box, Float top, Float floor) {
  ::steps(page, box);
  ::ends(page, box, top, floor);
}

void SOUND::VIEWS::WAVE::LEGEND::drop(GUI::Handle page) {
  for (Whole at = 0; at < ::COUNT; ++at) BOARDS::drop(page, ::named(at));
}
