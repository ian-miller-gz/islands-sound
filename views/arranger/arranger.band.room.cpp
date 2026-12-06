// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.split.regions.hpp"
#include "arranger.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float ORIGIN = 0.0f;

}  // namespace

auto SOUND::VIEWS::ARRANGER::TOOLS::roomed(
  GUI::Handle page, Whole region, GUI::Position wanted) -> GUI::Position {
  const View *unit = VIEWS::found(NAME);
  if (unit == nullptr) return wanted;
  const Float spare = SPLIT::depth(region) - SPLIT::hung(page, *unit);
  if (spare < ::ORIGIN) return wanted;
  const Float top = ::ORIGIN - SPLIT::inset(page);
  return {wanted.x, std::clamp(wanted.y, top, top + spare)};
}
