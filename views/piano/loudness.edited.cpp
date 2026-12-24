// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "piano.loudness.hpp"
#include "piano.notes.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace LOUDNESS = SOUND::VIEWS::ROLL::LOUDNESS;

constexpr STRING::Hot LINE = "edited";
constexpr STRING::Hot AT = " {}";

void joined(Vector<Whole> &rows, Whole row) {
  if (row != NONE && std::ranges::find(rows, row) == rows.end())
    rows.push_back(row);
}

}  // namespace

auto SOUND::VIEWS::ROLL::LOUDNESS::GET::turning() -> Whole {
  const Whole held = grasp();
  return held != NONE ? held : wheeled();
}

auto SOUND::VIEWS::ROLL::LOUDNESS::edited(GUI::Handle page) -> Vector<Whole> {
  Vector<Whole> rows = ROLL::chosen(page);
  ::joined(rows, GET::grasp());
  ::joined(rows, GET::wheeled());
  return rows;
}

void SOUND::VIEWS::ROLL::LOUDNESS::edited(SHELL::Session &session) {
  const Vector<Whole> rows = edited(document());
  const Vector<Stem> &shown = stems();
  String line = ::LINE;
  for (Whole at = 0; at < shown.size(); ++at)
    if (std::ranges::find(rows, shown[at].row) != rows.end())
      line += std::format(::AT, at);
  if (line != ::LINE) session.print(line);
}

auto SOUND::VIEWS::ROLL::LOUDNESS::loud(Float velocity) -> Whole {
  return Whole(std::lround(velocity * FULL));
}
