// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.internal.hpp"
#include "../views.tools.hpp"
#include "developer.panel.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;

constexpr STRING::Hot BAR = "split";
constexpr STRING::Hot ROOT = "root";
constexpr Float RIM = 2.0f;

struct Rect {
  Float west = 0.0f, north = 0.0f, east = 0.0f, south = 0.0f;
};

auto bounds(const GUI::Entry &entry) -> Rect {
  return {
    entry.origin.x, entry.origin.y, entry.origin.x + entry.measured.w,
    entry.origin.y + entry.measured.h};
}

auto crosses(const Rect &plate, const Rect &frame) -> Flag {
  const Flag apart = plate.east <= frame.west || plate.west >= frame.east ||
                     plate.south <= frame.north || plate.north >= frame.south;
  const Flag inside =
    plate.west >= frame.west + ::RIM && plate.east <= frame.east - ::RIM &&
    plate.north >= frame.north + ::RIM && plate.south <= frame.south - ::RIM;
  return !apart && !inside;
}

auto holder(GUI::Handle page, GUI::Entry entry) -> GUI::Entry {
  while (!entry.parent.empty() && entry.parent != ::ROOT)
    entry = GUI::GET::entry(page, entry.parent.c_str());
  return entry;
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::PANEL::covered(
  const Control &control, const GUI::Entry &entry) -> Flag {
  const GUI::Handle sheet = VIEWS::sheet();
  const GUI::Entry own =
    control.below ? GUI::Entry{} : ::holder(DEVELOPER::page(control), entry);
  const Float floor = std::max(own.depth, GUI::GET::entry(sheet, ::BAR).depth);
  const Rect frame = ::bounds(entry);
  return std::ranges::any_of(
    GUI::GET::roster(sheet), [&](const GUI::Entry &plate) {
      const Flag floats = plate.parent == ::ROOT || plate.id == TOOLS::PALETTE;
      return floats && plate.shown && plate.depth > floor &&
             plate.id != own.id && plate.parent != own.id &&
             ::crosses(::bounds(plate), frame);
    });
}
