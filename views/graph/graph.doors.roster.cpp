// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;
namespace WIRED = SOUND::VIEWS::WIRED;

constexpr STRING::Hot PLUGGED = "graph.palette.door.plugged";
constexpr STRING::Hot BUSSED = "graph.palette.door.bussed";
constexpr STRING::Hot TRACKED = "graph.palette.door.tracked";
constexpr STRING::Hot SOURCED = "graph.palette.door.sourced";
constexpr STRING::Hot SUNK = "graph.palette.door.sunk";
constexpr STRING::Hot NOTED = "graph.palette.door.noted";
constexpr STRING::Hot RECORDED = "graph.palette.door.recorded";

struct Row {
  STRING::Hot key, filing;
};

constexpr Row ROWS[] = {
  {::PLUGGED, ""},
  {::BUSSED, WIRED::BUSES},
  {::TRACKED, WIRED::TRACKS},
  {::SOURCED, WIRED::SOURCES},
  {::SUNK, WIRED::SINKS},
  {::NOTED, WIRED::NOTED},
  {::RECORDED, WIRED::INPUTS}};

}  // namespace

auto SOUND::VIEWS::WIRED::PALETTE::doors() -> Vector<Door> {
  Vector<Door> rows;
  for (const ::Row &row : ::ROWS)
    rows.push_back({TEXT::get(row.key), String(row.filing)});
  return rows;
}
