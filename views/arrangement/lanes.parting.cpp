// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "arrangement.internal.hpp"
#include "lanes.internal.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PARTED = "parting";
constexpr STRING::Hot LINE = "hairline";
constexpr Float WIDE = 1.0f;

VIEWS::Sided<VIEWS::Pool> pool;

auto line() -> String { return VIEWS::ARRANGEMENT::board() + "." + ::PARTED; }

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::parting() {
  const GUI::Handle page = document();
  const String id = ::line();
  if (VIEWS::absent(::pool())) {
    BOARDS::place(page, board().c_str(), "panel", id, {GUTTER, 0.0f}, {});
    GUI::set(page, id.c_str(), GUI::Style{::LINE});
    GUI::set(page, id.c_str(), GUI::Depth{HEADER});
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  }
  GUI::set(page, id.c_str(), GUI::Extent{::WIDE, deep()});
}
