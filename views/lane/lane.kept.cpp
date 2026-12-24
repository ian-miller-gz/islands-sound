// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../timeline.hpp"
#include "../piano/piano.notation.hpp"
#include "lane.internal.hpp"

namespace {
using namespace SOUND;
namespace LANE = SOUND::VIEWS::LANE;
namespace ROLL = SOUND::VIEWS::ROLL;

constexpr STRING::Hot COUNT = "lane faces {}";
constexpr STRING::Hot LINE =
  "face {} {} pan {} {} zoom {} {} number {} notation {} mapped {}";
constexpr STRING::Hot ABSENT = "none";
constexpr STRING::Hot SEPARATOR = ",";

auto number(Whole value) -> String {
  return value == NONE ? String(::ABSENT) : std::format("{}", value);
}

auto mapped(const Vector<String> &names) -> String {
  String said;
  for (const String &name : names)
    said += (said.empty() ? "" : ::SEPARATOR) + name;
  return said.empty() ? String(::ABSENT) : said;
}

auto stated(const LANE::Face &one) -> String {
  return std::format(
    ::LINE, one.track, one.lane, one.pan.x, one.pan.y, one.zoom.value,
    one.zoom.down, ::number(one.number),
    ROLL::DRAWINGS[ROLL::clamp(one.drawing)].notation, ::mapped(one.mapped));
}

auto stands(const VIEWS::LANE::Mark &mark) -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  return mark.track < tracks.size() &&
         mark.lane < tracks[mark.track].lanes.size();
}

auto found(const VIEWS::LANE::Mark &mark) -> LANE::Face * {
  if (!::stands(mark)) return nullptr;
  const ARRANGEMENT::Track &track = TIMELINE::held().tracks[mark.track];
  const String lane = LANE::keyed(track, mark.lane);
  for (LANE::Face &one : LANE::records()) {
    if (!LANE::owns(one, track) || one.lane != lane) continue;
    one.track = track.name;
    one.root = track.root;
    return &one;
  }
  return nullptr;
}

}  // namespace

auto SOUND::VIEWS::LANE::records() -> std::deque<Face> & {
  static std::deque<Face> held;
  return held;
}

auto SOUND::VIEWS::LANE::faced(const Mark &mark) -> Face & {
  static Face spare;
  if (Face *held = ::found(mark); held != nullptr) return *held;
  if (!::stands(mark)) return spare = {};
  const ARRANGEMENT::Track &track = TIMELINE::held().tracks[mark.track];
  records().push_back({.track = track.name, .lane = keyed(track, mark.lane)});
  records().back().root = track.root;
  return records().back();
}

auto SOUND::VIEWS::LANE::seen(const Mark &mark) -> const Face & {
  static const Face resting;
  const Face *held = ::found(mark);
  return held == nullptr ? resting : *held;
}

void SOUND::VIEWS::LANE::faces(SHELL::Session &session) {
  if (records().empty()) return;
  session.print(std::format(::COUNT, records().size()));
  for (const Face &one : records()) session.print(::stated(one));
}

auto SOUND::VIEWS::LANE::owns(const Face &one, const ARRANGEMENT::Track &track)
  -> Flag {
  return one.root.empty() ? one.track == track.name : one.root == track.root;
}
