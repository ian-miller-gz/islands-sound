// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "params.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot REGION = "params";
constexpr Float FOOT = 2.0f;

}  // namespace

auto SOUND::VIEWS::RACK::hung(GUI::Handle page, const String &cell)
  -> GUI::Position {
  const GUI::Position at = GUI::GET::origin(page, cell.c_str());
  const GUI::Position corner = GUI::GET::origin(page, ::REGION);
  const Float top = at.y - corner.y;
  const Float tall = GUI::GET::extent(page, PLATE).h;
  const Float below = top + GUI::GET::measured(page, cell.c_str()).h + ::FOOT;
  const GUI::Extent region = GUI::GET::measured(page, ::REGION);
  const Float above = std::max(top - ::FOOT - tall, -corner.y);
  const Float wide = GUI::GET::extent(page, PLATE).w;
  const Float west = std::max(std::min(at.x - corner.x, region.w - wide), 0.0f);
  return {west, below + tall <= region.h ? below : above};
}
