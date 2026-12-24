// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/gui/nga.hpp>

#include "../commands.hpp"
#include "views.ends.hpp"
#include "views.pull.hpp"

namespace {
using namespace SOUND;
using VIEWS::ENDS::Bed;
using VIEWS::ENDS::Line;
using VIEWS::ENDS::Pool;

constexpr STRING::Hot INKED = "endline", FAINT = "endfaint";
constexpr Float NORTH = 0.0f;
constexpr Float HALF = 0.5f;

auto gripped(const Bed &bed, Whole row) -> String {
  return VIEWS::ENDS::named(bed, row) + "." + VIEWS::ENDS::GRIP;
}

void fetched(const Bed &bed, const Line &line) {
  const Whole pulse = bed.read();
  const Whole length = pulse > line.opens ? pulse - line.opens : 0;
  COMMANDS::lengthened(line.stock, VIEWS::ENDS::snapped(bed, line, length));
}

void written(GUI::Handle page, const Bed &bed, const Line &line, Whole row) {
  if (VIEWS::PULL::abandoned(::gripped(bed, row))) return;
  if (bed.read != nullptr) return ::fetched(bed, line);
  COMMANDS::lengthened(
    line.stock, VIEWS::ENDS::reached(page, bed, line, ::gripped(bed, row)));
}

void dressed(GUI::Handle page, const Bed &bed, const String &grip) {
  const String head = grip + "." + VIEWS::ENDS::HEAD;
  const String run = grip + "." + VIEWS::ENDS::RUN;
  GUI::set(page, grip.c_str(), GUI::Depth{bed.over});
  GUI::set(page, head.c_str(), GUI::Visibility{!bed.still});
  GUI::set(page, run.c_str(), GUI::Style{bed.still ? ::FAINT : ::INKED});
}

void hung(
  GUI::Handle page, const Bed &bed, const String &grip, Float wide,
  const Line &line) {
  const Float deep = VIEWS::ENDS::deepened(bed, line);
  const Float reach = bed.still ? ::NORTH : wide;
  GUI::set(page, grip.c_str(), GUI::Extent{reach, deep});
  ::dressed(page, bed, grip);
  const String head = grip + "." + VIEWS::ENDS::HEAD;
  const Float seen = GUI::NGA::GET::pan(page, bed.board.c_str()).y - line.top;
  GUI::set(
    page, head.c_str(),
    GUI::Position{::NORTH, std::clamp(seen, ::NORTH, deep - wide)});
  GUI::set(page, head.c_str(), GUI::Extent{wide, wide});
  const String run = grip + "." + VIEWS::ENDS::RUN;
  GUI::set(page, run.c_str(), GUI::Position{wide * ::HALF, ::NORTH});
  GUI::set(page, run.c_str(), GUI::Ends{{::NORTH, deep}});
}

void laid(
  GUI::Handle page, const Bed &bed, const Line &line, Whole row, Pool &pool) {
  const String id = VIEWS::ENDS::named(bed, row);
  const String grip = ::gripped(bed, row);
  const Float wide = VIEWS::ENDS::headed(bed);
  GUI::set(
    page, id.c_str(), GUI::Position{line.west - wide * ::HALF, line.top});
  GUI::set(
    page, id.c_str(),
    GUI::Extent{line.room + wide, VIEWS::ENDS::deepened(bed, line)});
  ::hung(page, bed, grip, wide, line);
  const Float at = VIEWS::ENDS::placed(bed, line);
  if (pool.worn[row] == at) return;
  GUI::set(page, grip.c_str(), GUI::Position{at, ::NORTH});
  pool.worn[row] = at;
}

}  // namespace

auto SOUND::VIEWS::ENDS::placed(const Bed &bed, const Line &line) -> Float {
  if (line.at != UNSET) return line.at;
  const Float at = Float(line.length - line.floor) / bed.grain;
  return std::clamp(at, 0.0f, line.room);
}

auto SOUND::VIEWS::ENDS::deepened(const Bed &bed, const Line &line) -> Float {
  return line.deep > 0.0f ? line.deep : bed.deep;
}

void SOUND::VIEWS::ENDS::lay(
  GUI::Handle page, const Bed &bed, const Vector<Line> &lines, Pool &pool) {
  if (lines.size() != pool.stood) build(page, bed, lines.size(), pool);
  for (Whole row = 0; row < lines.size(); ++row) {
    const String grip = ::gripped(bed, row);
    if (GUI::GET::moved(page, grip.c_str())) {
      ::written(page, bed, lines[row], row);
      release(grip);
      spread(page, bed, lines[row], row);
      pool.worn[row] = UNWORN;
      continue;
    }
    const Flag held = pulled(page, bed, lines[row], grip, pool.worn[row]);
    const Line drawn = followed(bed, lines[row]);
    spread(page, bed, drawn, row);
    ::laid(page, bed, held ? lines[row] : drawn, row, pool);
  }
}
