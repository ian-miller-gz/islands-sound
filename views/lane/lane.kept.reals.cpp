// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.kept.hpp"
#include "lane.internal.hpp"

namespace {
using namespace SOUND;
namespace LANE = SOUND::VIEWS::LANE;
namespace KEPT = SOUND::VIEWS::KEPT;

constexpr STRING::Hot FACES = "lane.faces";

struct Row {
  STRING::Hot leaf = "";
  Float &(*field)(LANE::Face &) = nullptr;
};

constexpr Row REALS[] = {
  {"x", [](LANE::Face &one) -> Float & { return one.pan.x; }},
  {"y", [](LANE::Face &one) -> Float & { return one.pan.y; }},
  {"across", [](LANE::Face &one) -> Float & { return one.zoom.value; }},
  {"down", [](LANE::Face &one) -> Float & { return one.zoom.down; }},
  {"sense", [](LANE::Face &one) -> Float & { return one.sense; }},
  {"gain", [](LANE::Face &one) -> Float & { return one.gain; }},
  {"range", [](LANE::Face &one) -> Float & { return one.range; }},
  {"deep", [](LANE::Face &one) -> Float & { return one.deep; }},
  {"density", [](LANE::Face &one) -> Float & { return one.density; }},
  {"entry.x", [](LANE::Face &one) -> Float & { return one.entry.pan.x; }},
  {"entry.y", [](LANE::Face &one) -> Float & { return one.entry.pan.y; }},
  {"entry.across",
   [](LANE::Face &one) -> Float & { return one.entry.zoom.value; }},
  {"entry.down",
   [](LANE::Face &one) -> Float & { return one.entry.zoom.down; }}};

}  // namespace

void SOUND::VIEWS::LANE::REALS::keep(FIELDS::Map &face, Whole n, Face &one) {
  for (const ::Row &row : ::REALS)
    face[KEPT::join(::FACES, n, row.leaf)] = row.field(one);
}

void SOUND::VIEWS::LANE::REALS::restore(
  const FIELDS::Map &face, Whole n, Face &one) {
  for (const ::Row &row : ::REALS)
    KEPT::number(face, KEPT::join(::FACES, n, row.leaf), row.field(one));
}
