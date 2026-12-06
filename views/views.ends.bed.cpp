// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../boards.hpp"
#include "views.ends.hpp"

namespace {
using namespace SOUND;
using VIEWS::ENDS::Bed;
using VIEWS::ENDS::Line;

constexpr STRING::Hot PANEL = "panel";
constexpr STRING::Hot MUTED = "loopbed";
constexpr Float NORTH = 0.0f;
constexpr Float HALF = 0.5f;

auto bedded(const Bed &bed, Whole row) -> String {
  return VIEWS::ENDS::named(bed, row) + "." + VIEWS::ENDS::LOOP;
}

}  // namespace

void SOUND::VIEWS::ENDS::spread(GUI::Handle page, const Bed &bed, Whole row) {
  const String id = ::bedded(bed, row);
  BOARDS::place(page, named(bed, row).c_str(), ::PANEL, id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{::MUTED});
  GUI::set(page, id.c_str(), GUI::Depth{bed.under - LAID});
}

void SOUND::VIEWS::ENDS::spread(
  GUI::Handle page, const Bed &bed, const Line &line, Whole row) {
  const String id = ::bedded(bed, row);
  const Float at = placed(bed, line);
  const Float wide = line.room - at;
  const Flag looped = line.length > 0 && wide > 0.0f;
  GUI::set(page, id.c_str(), GUI::Visibility{looped});
  if (!looped) return;
  GUI::set(page, id.c_str(), GUI::Position{at + headed(bed) * ::HALF, ::NORTH});
  GUI::set(page, id.c_str(), GUI::Extent{wide, bed.deep});
}
