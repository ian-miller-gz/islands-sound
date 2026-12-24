// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../views.internal.hpp"
#include "../views.raised.hpp"
#include "developer.internal.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
using DEVELOPER::Control;

constexpr STRING::Hot GROUND = "split.lower";

struct Found {
  Control control;
  Flag drawn = false;
};

auto found(GUI::Handle page, Flag below, GUI::Position point) -> Vector<Found> {
  Vector<Found> nodes;
  if (page == GUI::NONE) return nodes;
  for (const GUI::Entry &entry : GUI::GET::stack(page, point))
    if (entry.measured.w > 0.0f && entry.measured.h > 0.0f)
      nodes.push_back({{entry.id, below}, entry.drawn});
  return nodes;
}

auto lower(GUI::Position point) -> Flag {
  namespace SPLIT = SOUND::VIEWS::SPLIT;
  if (SPLIT::lower() == NONE || VIEWS::RAISED::up()) return false;
  const GUI::Position corner = GUI::GET::origin(VIEWS::sheet(), ::GROUND);
  const GUI::Extent size = GUI::GET::measured(VIEWS::sheet(), ::GROUND);
  return GUI::GET::visibility(VIEWS::sheet(), ::GROUND) &&
         point.x >= corner.x && point.x < corner.x + size.w &&
         point.y >= corner.y && point.y < corner.y + size.h;
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::PICK::stack(GUI::Position point)
  -> Vector<Control> {
  const Flag below = ::lower(point);
  const GUI::Handle twin = SPLIT::lower() == NONE ? GUI::NONE : SPLIT::second();
  Vector<Found> all = ::found(below ? twin : sheet(), below, point);
  std::ranges::copy(
    ::found(below ? sheet() : twin, !below, point), std::back_inserter(all));
  std::ranges::stable_partition(all, &Found::drawn);
  Vector<Control> controls;
  std::ranges::transform(all, std::back_inserter(controls), &Found::control);
  return controls;
}
