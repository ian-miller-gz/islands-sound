// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "../views.attention.hpp"
#include "mixer.internal.hpp"

namespace {
using namespace SOUND;

VIEWS::Sided<Whole> attended;

}  // namespace

auto SOUND::VIEWS::MIXER::west(GUI::Handle page) -> Float {
  return GUI::NGA::GET::pan(page, board().c_str()).x;
}

auto SOUND::VIEWS::MIXER::room(GUI::Handle page, const Desk &desk) -> Float {
  const Float sight = GUI::GET::measured(page, board().c_str()).w;
  return sight - (desk.mastered ? STEP : 0.0f);
}

auto SOUND::VIEWS::MIXER::rolled(const Desk &desk) -> Whole {
  return desk.strips.size() - (desk.mastered ? 1 : 0);
}

void SOUND::VIEWS::MIXER::scroll(
  GUI::Handle page, const Desk &desk, Float west) {
  const Float most =
    std::max(Float(rolled(desk)) * STEP - room(page, desk), 0.0f);
  GUI::NGA::set(
    page, board().c_str(), GUI::NGA::Pan{std::clamp(west, 0.0f, most), 0.0f});
}

void SOUND::VIEWS::MIXER::follow(GUI::Handle page, const Desk &desk) {
  const Whole track = ATTENTION::attended();
  if (track == ::attended()) return;
  ::attended() = track;
  for (Whole at = 0; at < rolled(desk); ++at) {
    if (desk.strips[at].track != track) continue;
    const Float stands = Float(at) * STEP, held = west(page);
    scroll(
      page, desk, std::clamp(held, stands + STEP - room(page, desk), stands));
  }
}
