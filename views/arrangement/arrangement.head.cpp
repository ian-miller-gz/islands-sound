// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/playhead.hpp>

#include "../../boards.hpp"
#include "../../transport.hpp"
#include "arrangement.internal.hpp"
#include "head.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot HEAD = "head";
constexpr STRING::Hot MARKED = "playhead";
constexpr Float HAIR = 2.0f;
constexpr Float NORTH = 0.0f;

VIEWS::Sided<VIEWS::Pool> pool;

auto blade() -> String { return VIEWS::ARRANGEMENT::board() + "." + ::HEAD; }

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::head() {
  const GUI::Handle page = document();
  const String id = ::blade();
  if (VIEWS::absent(::pool())) {
    BOARDS::place(page, board().c_str(), "panel", id, {}, {::HAIR, MARGIN});
    GUI::set(page, id.c_str(), GUI::Style{::MARKED});
    GUI::set(page, id.c_str(), GUI::Depth{BLADE});
  }
  const Float scale = scaled();
  const GUI::SAC::PLAYHEAD::Mark mark =
    GUI::SAC::PLAYHEAD::blade(across(VIEWS::clock()), scale, ::HAIR);
  const Flag clear = !gutter(across(VIEWS::clock()) + ::HAIR / scale);
  if (GUI::GET::visibility(page, id.c_str()) != clear)
    GUI::set(page, id.c_str(), GUI::Visibility{clear});
  GUI::set(page, id.c_str(), GUI::Position{mark.at, ::NORTH});
  GUI::set(page, id.c_str(), GUI::Extent{mark.wide, deep()});
}
