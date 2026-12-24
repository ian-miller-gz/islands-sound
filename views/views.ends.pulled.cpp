// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../inventory.hpp"
#include "views.ends.hpp"
#include "views.pull.hpp"

namespace {
using namespace SOUND;
using VIEWS::ENDS::Bed;
using VIEWS::ENDS::Line;

struct Pulled {
  String grip;
  Whole stock = NONE, length = 0;
};
Pulled hand;

auto most(const Bed &bed, const Line &line) -> Whole {
  if (line.most != 0) return line.most;
  return line.floor + Whole(std::lround(line.room * bed.grain));
}

}  // namespace

auto SOUND::VIEWS::ENDS::snapped(const Bed &bed, const Line &line, Whole length)
  -> Whole {
  if (bed.snap == 0) return length;
  const Whole at = line.opens + length;
  const Whole landed = (at + bed.snap / 2) / bed.snap * bed.snap;
  return std::clamp(
    landed > line.opens ? landed - line.opens : 0, line.floor,
    ::most(bed, line));
}

auto SOUND::VIEWS::ENDS::reached(
  GUI::Handle page, const Bed &bed, const Line &line, const String &grip)
  -> Whole {
  const Float at =
    std::clamp(GUI::GET::position(page, grip.c_str()).x, 0.0f, line.room);
  return snapped(bed, line, line.floor + Whole(std::lround(at * bed.grain)));
}

auto SOUND::VIEWS::ENDS::pulled(
  GUI::Handle page, const Bed &bed, const Line &line, const String &grip,
  Float &worn) -> Flag {
  const Flag still =
    worn == UNWORN || GUI::GET::position(page, grip.c_str()).x == worn;
  if (!still) PULL::stand(grip);
  if (still || PULL::abandoned(grip)) {
    release(grip);
    if (!still) worn = UNWORN;
    return false;
  }
  if (bed.read == nullptr)
    ::hand = {grip, line.stock, reached(page, bed, line, grip)};
  return true;
}

void SOUND::VIEWS::ENDS::release(const String &grip) {
  if (::hand.grip == grip) ::hand = {};
}

auto SOUND::VIEWS::ENDS::followed(const Bed &bed, const Line &line) -> Line {
  Line drawn = line;
  if (
    line.stock != NONE && ::hand.stock == line.stock &&
    PULL::standing(::hand.grip))
    drawn.length = std::min(::hand.length, ::most(bed, line));
  return drawn;
}

auto SOUND::VIEWS::ENDS::length(Whole stock) -> Whole {
  if (stock != NONE && ::hand.stock == stock && PULL::standing(::hand.grip))
    return ::hand.length;
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  return stock < stocks.size() ? INVENTORY::length(stocks[stock]) : 0;
}
