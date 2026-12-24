// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <limits>
#include <numeric>

#include "views.flags.hpp"

namespace {
using namespace SOUND;
using VIEWS::Cloth;
using VIEWS::Flight;

constexpr Float HALVED = 2.0f;
constexpr Float FAR = std::numeric_limits<Float>::max();
constexpr Float STILL = 0.0f;

struct Reach {
  Float west = 0.0f, east = 0.0f, down = 0.0f;
};

auto reached(const Flight &flight) -> Reach {
  if (flight.closing)
    return {flight.place - flight.wide, flight.place, flight.down};
  return {flight.place, flight.place + flight.wide, flight.down};
}

auto covers(const Reach &one, const Reach &two) -> Flag {
  return one.down == two.down && one.west < two.east && two.west < one.east;
}

auto ahead(const Flight &flight, const Flight &other) -> Float {
  return flight.closing ? flight.place - other.place
                        : other.place - flight.place;
}

auto room(const Vector<Cloth> &row, Whole at) -> Float {
  const Flight &flight = row[at].flight;
  Float gap = ::FAR;
  const Flight *met = nullptr;
  for (Whole other = 0; other < row.size(); ++other) {
    const Float apart = ::ahead(flight, row[other].flight);
    if (other == at || !row[other].flight.shown) continue;
    if (row[other].flight.down != flight.down) continue;
    if (apart <= ::STILL || apart >= gap) continue;
    gap = apart;
    met = &row[other].flight;
  }
  if (met == nullptr || met->closing == flight.closing) return gap;
  return std::max(gap - met->wide, gap / ::HALVED);
}

void shortened(Vector<Cloth> &row) {
  Vector<Float> rooms;
  for (Whole at = 0; at < row.size(); ++at) rooms.push_back(::room(row, at));
  for (Whole at = 0; at < row.size(); ++at)
    row[at].flight.wide =
      std::min(row[at].flight.wide, std::max(rooms[at], VIEWS::ENDED));
}

void tiered(Vector<Cloth> &row) {
  Vector<Whole> order(row.size());
  std::iota(order.begin(), order.end(), 0);
  std::ranges::stable_sort(
    order, {}, [&](Whole at) { return row[at].flight.place; });
  Vector<Reach> laid[VIEWS::TIERS];
  for (const Whole at : order) {
    Flight &flight = row[at].flight;
    if (!flight.shown) continue;
    const Reach reach = ::reached(flight);
    const auto covered = [&](const Reach &one) { return ::covers(one, reach); };
    Whole tier = 0;
    while (tier + 1 < VIEWS::TIERS && std::ranges::any_of(laid[tier], covered))
      ++tier;
    flight.tier = tier;
    laid[tier].push_back(reach);
  }
}

}  // namespace

void SOUND::VIEWS::flown(const String &strip, Vector<Cloth> &row) {
  ::shortened(row);
  ::tiered(row);
  for (const Cloth &cloth : row) {
    fly(strip, cloth.id, cloth.flight);
    if (!cloth.flight.worded) continue;
    const Float letter = cloth.flight.free ? PRINTED : LETTERED;
    fielded(cloth.id, cloth.stem, cloth.text, letter);
  }
}
