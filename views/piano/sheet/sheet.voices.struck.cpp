// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.voices.hpp"

#include "../piano.heads.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Part;

auto footed(const SHEET::Tone &tone) -> Whole {
  const ROLL::Drum *drum = ROLL::GET::drum(tone.sound.pitch);
  return drum != nullptr && drum->foot ? 1 : 0;
}

auto closed(const SHEET::Bar &bar, Whole from) -> Whole {
  return std::min((from / bar.beat + 1) * bar.beat, bar.length);
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::struck(
  const Vector<const Tone *> &tones, const Bar &bar) -> Vector<Part> {
  Vector<Part> parts;
  for (Whole voice : {0, 1}) {
    const Whole first = parts.size();
    for (const Tone *tone : tones) {
      if (::footed(*tone) != voice || tone->from < bar.at) continue;
      const Whole from = tone->from - bar.at;
      if (parts.size() > first && parts.back().from == from) {
        parts.back().tones.push_back(tone);
        continue;
      }
      if (parts.size() > first)
        parts.back().to = std::min(parts.back().to, from);
      parts.push_back({from, ::closed(bar, from), voice, {tone}});
    }
  }
  return parts;
}
