// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../piano/piano.notation.hpp"
#include "../views.kept.hpp"
#include "lane.internal.hpp"

namespace {
using namespace SOUND;
namespace LANE = SOUND::VIEWS::LANE;
namespace KEPT = SOUND::VIEWS::KEPT;
namespace ROLL = SOUND::VIEWS::ROLL;

constexpr STRING::Hot FACES = "lane.faces";
constexpr STRING::Hot DRAWING = "drawing";
constexpr STRING::Hot NOTATION = "notation";
constexpr STRING::Hot PRESENTATION = "presentation";
constexpr Whole ANY = NONE;

struct Rule {
  Whole notation = ANY;
  Whole presentation = ANY;
  Whole drawing = ROLL::RESTING;
};

constexpr Rule RULES[] = {
  {ROLL::PERCUSSION, ANY, ROLL::find("percussion")},
  {ROLL::TONAL, ROLL::PRESENTATION::STAFF, ROLL::find("staff")},
  {ANY, ANY, ROLL::find("grid")}};
static_assert(std::ranges::none_of(RULES, [](const Rule &rule) {
  return rule.drawing == NONE;
}));

auto fits(Whole rule, Whole held) -> Flag {
  return rule == ANY || rule == held;
}

}  // namespace

void SOUND::VIEWS::LANE::migrate(const FIELDS::Map &face, Whole n, Face &one) {
  Whole drawing = NONE;
  if (KEPT::number(face, KEPT::join(::FACES, n, ::DRAWING), drawing)) return;
  Whole notation = ROLL::TONAL;
  Whole presentation = ROLL::PRESENTATION::GRID;
  KEPT::number(face, KEPT::join(::FACES, n, ::NOTATION), notation);
  KEPT::number(face, KEPT::join(::FACES, n, ::PRESENTATION), presentation);
  for (const ::Rule &rule : ::RULES)
    if (
      ::fits(rule.notation, notation) &&
      ::fits(rule.presentation, presentation)) {
      one.drawing = rule.drawing;
      return;
    }
}
