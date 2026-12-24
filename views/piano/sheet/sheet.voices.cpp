// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.voices.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Part;

constexpr Whole VOICES = 2;

auto gathered(const Vector<const SHEET::Tone *> &tones, const SHEET::Bar &bar)
  -> Vector<Part> {
  Vector<Part> parts;
  for (const SHEET::Tone *tone : tones) {
    const Whole from = tone->from > bar.at ? tone->from - bar.at : 0;
    const Whole to = std::min(tone->to - bar.at, bar.length);
    const auto held = std::ranges::find_if(
      parts, [&](const Part &one) { return one.from == from && one.to == to; });
    if (held != parts.end())
      held->tones.push_back(tone);
    else
      parts.push_back({from, to, 0, {tone}});
  }
  return parts;
}

auto highest(const Part &part) -> Integer {
  return std::ranges::min(part.tones, {}, &SHEET::Tone::seat)->seat;
}

auto joined(
  const Vector<Part> &parts, const Whole (&last)[VOICES], const Part &part)
  -> Whole {
  Whole best = NONE, least = NONE;
  for (const Whole at : last) {
    if (parts[at].from != part.from) continue;
    const Whole to = parts[at].to;
    const Whole apart = to > part.to ? to - part.to : part.to - to;
    if (apart < least) best = at, least = apart;
  }
  return best;
}

void merged(Part &into, Part &part) {
  into.to = std::min(into.to, part.to);
  into.tones.insert(into.tones.end(), part.tones.begin(), part.tones.end());
  part.to = part.from;
}

void seat(Vector<Part> &parts, Whole at, Whole (&last)[VOICES]) {
  Part &part = parts[at];
  const auto free = [&](Whole voice) {
    return last[voice] == NONE || parts[last[voice]].to <= part.from;
  };
  const auto above = [&](Whole voice) {
    return last[voice] != NONE &&
           ::highest(parts[last[voice]]) < ::highest(part);
  };
  if (free(0) && free(1))
    part.voice = 0;
  else if (free(0) || free(1))
    part.voice = free(0) ? 0 : 1;
  else if (const Whole mate = ::joined(parts, last, part); mate != NONE)
    return ::merged(parts[mate], part);
  else {
    part.voice = above(0) ? 1 : 0;
    parts[last[part.voice]].to = part.from;
  }
  last[part.voice] = at;
}

void turned(Vector<Part> &parts) {
  Integer sums[VOICES] = {}, counts[VOICES] = {};
  for (const Part &part : parts)
    sums[part.voice] += ::highest(part), ++counts[part.voice];
  if (counts[0] == 0 || counts[1] == 0) return;
  if (sums[0] * counts[1] <= sums[1] * counts[0]) return;
  for (Part &part : parts) part.voice = 1 - part.voice;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::parted(
  const Vector<const Tone *> &tones, const Bar &bar) -> Vector<Part> {
  Vector<Part> parts = ::gathered(tones, bar);
  std::ranges::sort(parts, [](const Part &one, const Part &two) {
    if (one.from != two.from) return one.from < two.from;
    return ::highest(one) < ::highest(two);
  });
  Whole last[VOICES] = {NONE, NONE};
  for (Whole at = 0; at < parts.size(); ++at) ::seat(parts, at, last);
  std::erase_if(parts, [](const Part &one) { return one.to <= one.from; });
  ::turned(parts);
  return parts;
}
