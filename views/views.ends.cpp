// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/gui/nga.hpp>

#include "../commands.hpp"
#include "views.ends.hpp"

namespace {
using namespace SOUND;
using VIEWS::ENDS::Bed;
using VIEWS::ENDS::Line;
using VIEWS::ENDS::Pool;

constexpr Float NORTH = 0.0f;
constexpr Float UNWORN = -1.0f;
constexpr Float HALF = 0.5f;

auto snapped(const Bed &bed, const Line &line, Whole length) -> Whole {
  if (bed.snap == 0) return length;
  const Whole at = line.opens + length;
  const Whole landed = (at + bed.snap / 2) / bed.snap * bed.snap;
  const Whole most = line.floor + Whole(std::lround(line.room * bed.grain));
  return std::clamp(
    landed > line.opens ? landed - line.opens : 0, line.floor, most);
}

auto gripped(const Bed &bed, Whole row) -> String {
  return VIEWS::ENDS::named(bed, row) + "." + VIEWS::ENDS::GRIP;
}

void written(GUI::Handle page, const Bed &bed, const Line &line, Whole row) {
  const String grip = ::gripped(bed, row);
  const Float at =
    std::clamp(GUI::GET::position(page, grip.c_str()).x, 0.0f, line.room);
  const Whole length = line.floor + Whole(std::lround(at * bed.grain));
  COMMANDS::lengthened(line.stock, ::snapped(bed, line, length));
}

void hung(
  GUI::Handle page, const Bed &bed, const String &grip, Float wide, Float top) {
  GUI::set(page, grip.c_str(), GUI::Extent{wide, bed.deep});
  const String head = grip + "." + VIEWS::ENDS::HEAD;
  const Float seen = GUI::NGA::GET::pan(page, bed.board.c_str()).y - top;
  GUI::set(
    page, head.c_str(),
    GUI::Position{::NORTH, std::clamp(seen, ::NORTH, bed.deep - wide)});
  GUI::set(page, head.c_str(), GUI::Extent{wide, wide});
  const String run = grip + "." + VIEWS::ENDS::RUN;
  GUI::set(page, run.c_str(), GUI::Position{wide * ::HALF, ::NORTH});
  GUI::set(page, run.c_str(), GUI::Ends{{::NORTH, bed.deep}});
}

void laid(
  GUI::Handle page, const Bed &bed, const Line &line, Whole row, Pool &pool) {
  const String id = VIEWS::ENDS::named(bed, row);
  const String grip = ::gripped(bed, row);
  const Float wide = VIEWS::ENDS::headed(bed);
  GUI::set(
    page, id.c_str(), GUI::Position{line.west - wide * ::HALF, line.top});
  GUI::set(page, id.c_str(), GUI::Extent{line.room + wide, bed.deep});
  ::hung(page, bed, grip, wide, line.top);
  const Float at = VIEWS::ENDS::placed(bed, line);
  if (pool.worn[row] == at) return;
  GUI::set(page, grip.c_str(), GUI::Position{at, ::NORTH});
  pool.worn[row] = at;
}

}  // namespace

auto SOUND::VIEWS::ENDS::placed(const Bed &bed, const Line &line) -> Float {
  const Float at = Float(line.length - line.floor) / bed.grain;
  return std::clamp(at, 0.0f, line.room);
}

void SOUND::VIEWS::ENDS::lay(
  GUI::Handle page, const Bed &bed, const Vector<Line> &lines, Pool &pool) {
  if (lines.size() != pool.stood) build(page, bed, lines.size(), pool);
  for (Whole row = 0; row < lines.size(); ++row) {
    spread(page, bed, lines[row], row);
    const String grip = ::gripped(bed, row);
    if (GUI::GET::moved(page, grip.c_str())) {
      ::written(page, bed, lines[row], row);
      pool.worn[row] = ::UNWORN;
      continue;
    }
    ::laid(page, bed, lines[row], row, pool);
  }
}
