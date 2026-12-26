// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "../lane/lane.mark.hpp"
#include "../views.automate.hpp"
#include "../views.letters.hpp"
#include "arranger.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LEAF = "lane";
constexpr STRING::Hot SEPARATOR = " · ";
constexpr Float LETTER = 14.0f;
constexpr Float WIDE = 156.0f, SCOPED = 124.0f;

const String LABEL = String(VIEWS::ARRANGER::NAME) + "." + ::LEAF;

auto named(const VIEWS::LANE::Mark &mark) -> String {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (mark.track >= tracks.size()) return {};
  const ARRANGEMENT::Track &track = tracks[mark.track];
  if (mark.lane >= track.lanes.size()) return {};
  return track.name + ::SEPARATOR +
         VIEWS::AUTOMATE::titled(mark.track, mark.lane);
}

auto clipped() -> String {
  const VIEWS::LANE::Clip *clip = VIEWS::LANE::GET::scoped();
  const Inventory &pool = INVENTORY::held();
  if (clip == nullptr || clip->stock >= pool.stocks.size()) return {};
  return TIMELINE::called(pool, *clip);
}

}  // namespace

void SOUND::VIEWS::ARRANGER::label() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  const Whole kind = turned();
  const String lane = kind == NONE ? String() : ::named(LANE::edited(kind));
  const String clip = lane.empty() ? String() : ::clipped();
  const String text = clip.empty() ? lane : lane + ::SEPARATOR + clip;
  const Float wide = LANE::GET::scoped() == nullptr ? ::WIDE : ::SCOPED;
  const String shown =
    VIEWS::LETTERS::cropped(clip.empty() ? lane : clip, wide, ::LETTER);
  const Float deep = GUI::GET::extent(page, ::LABEL.c_str()).h;
  GUI::set(page, ::LABEL.c_str(), GUI::Extent{wide, deep});
  GUI::set(page, ::LABEL.c_str(), GUI::Visibility{!text.empty()});
  GUI::set(page, ::LABEL.c_str(), GUI::Text{shown});
  GUI::TIP::note(page, ::LABEL.c_str(), shown == text ? String() : text);
}
