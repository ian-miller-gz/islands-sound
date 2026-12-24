// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "../../stage.hpp"
#include "mixer.internal.hpp"

namespace {
using namespace SOUND;
namespace MIXER = SOUND::VIEWS::MIXER;

constexpr Float NOTCH = 0.5f, FINE = 0.1f;
constexpr STRING::Hot SLOT = ".slot", CAP = ".slot.cap",
                      MARK = ".slot.cap.mark";

auto over(const String &hover, const String &id) -> Flag {
  return hover == id + ::SLOT || hover == id + ::CAP || hover == id + ::MARK;
}

auto pointed(GUI::Handle page, const MIXER::Desk &desk) -> String {
  const String hover = GUI::GET::hover(page);
  if (desk.mastered && ::over(hover, MIXER::pinned()))
    return desk.strips.back().root;
  const Whole first =
    Whole(GUI::NGA::GET::pan(page, MIXER::board().c_str()).x / MIXER::STEP);
  for (Whole at = 0; first + at < desk.strips.size(); ++at)
    if (::over(hover, MIXER::named(at))) return desk.strips[first + at].root;
  return {};
}

}  // namespace

void SOUND::VIEWS::MIXER::wheel(GUI::Handle page, const Desk &desk) {
  const GUI::NGA::Wheel turn = GUI::NGA::GET::wheel(page, board().c_str());
  if (turn.turns == 0.0f) return;
  const String root = ::pointed(page, desk);
  if (root.empty())
    return scroll(
      page, desk,
      GUI::NGA::GET::pan(page, board().c_str()).x - turn.turns * STEP);
  const Address volume = LEVELS::address(root, STAGE::VOLUME);
  const Float by = turn.turns * (turn.shift ? ::FINE : ::NOTCH);
  LEVELS::turn(
    volume,
    std::clamp(LEVELS::value(volume) + by, STAGE::SILENT, STAGE::LOUDEST));
}
