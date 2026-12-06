// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../lane/lane.face.hpp"
#include "../views.kept.hpp"
#include "../views.split.regions.hpp"
#include "door.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PAGE = "page";
constexpr STRING::Hot LOWER = "lower.page";
constexpr STRING::Hot X = ".x";
constexpr STRING::Hot Y = ".y";
constexpr STRING::Hot DOCKED = ".session";

auto key(STRING::Hot leaf) -> String {
  return String(VIEWS::ARRANGER::NAME) + "." + leaf;
}

void turned(const FIELDS::Map &face, Whole region, Whole kind) {
  namespace LANE = VIEWS::LANE;
  if (kind == NONE || LANE::marked(face)) {
    VIEWS::ARRANGER::turned(region, kind);
    return;
  }
  const LANE::Mark mark = LANE::edited(kind);
  if (mark.lane != NONE) LANE::mark(mark.track, mark.lane);
  VIEWS::ARRANGER::turned(region, NONE);
}

auto seat(Whole at) -> String {
  const Whole regions = std::size(VIEWS::SPLIT::REGIONS);
  const String stem = ::key(VIEWS::SPLIT::REGIONS[at % regions]);
  return at < regions ? stem : stem + ::DOCKED;
}

void placed(FIELDS::Map &face) {
  const auto places = VIEWS::ARRANGER::TOOLS::GET::places();
  for (Whole at = 0; at < places.size(); ++at) {
    face[::seat(at) + ::X] = places[at].x;
    face[::seat(at) + ::Y] = places[at].y;
  }
}

void placed(const FIELDS::Map &face) {
  const Whole regions = std::size(VIEWS::SPLIT::REGIONS);
  const auto held = VIEWS::ARRANGER::TOOLS::GET::places();
  Vector<GUI::Position> places(held.begin(), held.end());
  Flag found[std::size(VIEWS::SPLIT::REGIONS)] = {true, true};
  for (Whole at = 0; at < places.size(); ++at)
    found[at / regions] =
      VIEWS::KEPT::number(face, ::seat(at) + ::X, places[at].x) &&
      VIEWS::KEPT::number(face, ::seat(at) + ::Y, places[at].y) &&
      found[at / regions];
  if (found[0]) VIEWS::ARRANGER::TOOLS::restore(places, found[1]);
}

}  // namespace

void SOUND::VIEWS::ARRANGER::keep(FIELDS::Map &face) {
  face[::key(::PAGE)] = String(spoken(SPLIT::UPPER));
  face[::key(::LOWER)] = String(spoken(SPLIT::BELOW));
  ::placed(face);
  LANE::keep(face);
}

void SOUND::VIEWS::ARRANGER::carry(Whole region, FIELDS::Map &facts) {
  facts[::key(::PAGE)] = String(spoken(region));
}

void SOUND::VIEWS::ARRANGER::carried(Whole region, const FIELDS::Map &facts) {
  String page;
  if (KEPT::text(facts, ::key(::PAGE), page)) turned(region, KIND::meant(page));
}

void SOUND::VIEWS::ARRANGER::restore(const FIELDS::Map &face) {
  LANE::restore(face);
  ::placed(face);
  String said;
  if (KEPT::text(face, ::key(::PAGE), said))
    ::turned(face, SPLIT::UPPER, KIND::meant(said));
  if (KEPT::text(face, ::key(::LOWER), said))
    ::turned(face, SPLIT::BELOW, KIND::meant(said));
}
