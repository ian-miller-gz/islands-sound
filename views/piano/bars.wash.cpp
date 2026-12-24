// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../boards.hpp"
#include "piano.bars.hpp"
#include "piano.washes.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot BED = "barwash";

auto named() -> String { return VIEWS::ROLL::board() + "." + ::BED; }

void stand(GUI::Handle page, const String &id) {
  if (GUI::GET::visibility(page, id.c_str())) return;
  BOARDS::place(page, VIEWS::ROLL::board().c_str(), "panel", id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{::BED});
  GUI::set(page, id.c_str(), GUI::Depth{VIEWS::ROLL::OVER});
}

}  // namespace

void SOUND::VIEWS::ROLL::BARS::washed(const Bar &bar) {
  const GUI::Handle page = document();
  const String id = ::named();
  ::stand(page, id);
  const SYSTEMS::Piece lies = SYSTEMS::cut(bar.from, bar.to).front();
  GUI::set(page, id.c_str(), GUI::Position{lies.from, lies.top});
  GUI::set(page, id.c_str(), GUI::Extent{lies.to - lies.from, lies.deep});
}

void SOUND::VIEWS::ROLL::SHED::bars() {
  const GUI::Handle page = document();
  if (GUI::GET::visibility(page, ::named().c_str()))
    BOARDS::drop(page, ::named());
}
