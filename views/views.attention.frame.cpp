// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../control.hpp"
#include "../graph.hpp"
#include "../timeline.hpp"
#include "views.attention.hpp"
#include "views.split.hpp"

namespace {
using namespace SOUND;
namespace ATTENTION = SOUND::VIEWS::ATTENTION;

constexpr STRING::Hot LIST = "tracks";

auto rows() -> String { return String(::LIST) + "." + VIEWS::ROWS; }

void follow() {
  const ATTENTION::Slot &slot = ATTENTION::get(ATTENTION::shown());
  GUI::set(VIEWS::WINDOWS::face(), ::rows().c_str(), GUI::Cursor{slot.track});
  CONTROL::aim(slot.node);
}

struct Stand {
  Whole track = NONE, slot = NONE, clears = 0;
};

Stand stood;

void turned() {
  ATTENTION::Slot &slot = ATTENTION::get(ATTENTION::shown());
  if (GUI::GET::selected(VIEWS::WINDOWS::face(), ::rows().c_str()))
    ATTENTION::aim(slot, {});
  const Stand now = {
    ATTENTION::attended(slot), ATTENTION::shown(), ATTENTION::cleared()};
  const Stand was = std::exchange(::stood, now);
  if (now.track == was.track || now.track == NONE) return;
  if (now.slot != was.slot || now.clears != was.clears) return;
  const String owner = GRAPH::claimed(ATTENTION::aimed(slot));
  if (!owner.empty() && owner != TIMELINE::held().tracks[now.track].root)
    ATTENTION::aim(slot, {});
}

}  // namespace

void SOUND::VIEWS::ATTENTION::frame() {
  const Whole now = fronted();
  if (now == shown()) return ::turned();
  attended(get(shown()));
  aimed(get(shown()));
  show(now);
  ::follow();
}
