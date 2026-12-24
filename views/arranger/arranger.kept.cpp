// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../lane/lane.face.hpp"
#include "../lane/lane.kept.hpp"
#include "../views.kept.hpp"
#include "../views.split.regions.hpp"
#include "door.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PAGE = "page";
constexpr STRING::Hot LOWER = "lower.page";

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

}  // namespace

void SOUND::VIEWS::ARRANGER::keep(FIELDS::Map &face) {
  face[::key(::PAGE)] = String(spoken(SPLIT::UPPER));
  face[::key(::LOWER)] = String(spoken(SPLIT::BELOW));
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
  String said;
  if (KEPT::text(face, ::key(::PAGE), said))
    ::turned(face, SPLIT::UPPER, KIND::meant(said));
  if (KEPT::text(face, ::key(::LOWER), said))
    ::turned(face, SPLIT::BELOW, KIND::meant(said));
}
