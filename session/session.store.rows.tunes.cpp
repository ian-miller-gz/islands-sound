// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "session.store.span.hpp"

using namespace SOUND;
using Clip = ARRANGEMENT::TRACK::LANE::Clip;
using Tune = ARRANGEMENT::TRACK::LANE::Tune;

auto SOUND::SESSION::tuned(const Clip &span) -> String {
  String text;
  for (const Tune &tune : span.tunes)
    text += std::format("pt {} {} {}\n", tune.at, tune.frames, tune.cents);
  if (!span.name.empty()) text += std::format("pn {}\n", span.name);
  return text;
}

void SOUND::SESSION::tune(
  const String &tag, std::istringstream &line, Clip &span) {
  if (tag == HUNGNAME) return void(std::getline(line >> std::ws, span.name));
  Tune tune;
  if (line >> tune.at >> tune.frames >> tune.cents) span.tunes.push_back(tune);
}

void SOUND::SESSION::tune(
  const String &tag, std::istringstream &line, ARRANGEMENT::TRACK::Lane &lane) {
  if (!lane.outtakes.empty()) return tune(tag, line, lane.outtakes.back());
  if (!lane.clips.empty()) tune(tag, line, lane.clips.back());
}

void SOUND::SESSION::hung(
  const String &tag, std::istringstream &line, ARRANGEMENT::TRACK::Lane &lane) {
  if (tag == FORCED)
    force(line, lane);
  else if (hangs(tag))
    tune(tag, line, lane);
  else
    (tag == "o" ? lane.outtakes : lane.clips).push_back(spanned(line));
}
