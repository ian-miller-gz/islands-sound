// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../inventory.hpp"
#include "../kind.hpp"
#include "timeline.derive.hpp"
#include "timeline.doors.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::TIMELINE::DERIVE;
using ARRANGEMENT::TRACK::LANE::Clip;

Whole seen = NONE;
Vector<Clip> firsts;

struct Waiting {
  Wait wait;
  Recipe key;
};

template <typename Visit>
void altered(Visit visit) {
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    for (const ARRANGEMENT::TRACK::Lane &lane : track.lanes) {
      if (lane.kind != KIND::AUDIO) continue;
      for (const Clip &clip : lane.clips)
        if (!neutral(clip) && !bare(clip.stock)) visit(clip);
    }
}

}  // namespace

auto SOUND::TIMELINE::DERIVE::waited(const Clip &clip, Whole head) -> Wait {
  if (clip.at + clip.frames <= head) return {true, clip.at};
  return {false, clip.at > head ? clip.at - head : 0};
}

void SOUND::TIMELINE::DERIVE::ahead(Whole edits) {
  if (std::exchange(::seen, edits) == edits) return;
  std::erase_if(entries(), [](const Entry &entry) {
    return entry.key.stirred != INVENTORY::stirred(entry.key.stock);
  });
  ::altered([](const Clip &clip) {
    const Recipe key = keyed(clip.stock, clip);
    if (found(key) == nullptr) want(key);
  });
}

void SOUND::TIMELINE::DERIVE::first(const Vector<Clip> &clips) {
  ::firsts = clips;
}

auto SOUND::TIMELINE::DERIVE::awaited(const Recipe &key) -> Flag {
  return std::ranges::any_of(::firsts, [&key](const Clip &clip) {
    return !neutral(clip) && keyed(clip.stock, clip) == key;
  });
}

auto SOUND::TIMELINE::DERIVE::awaited(Whole stock) -> Flag {
  return std::ranges::contains(::firsts, stock, &Clip::stock);
}

void SOUND::TIMELINE::DERIVE::ordered(Vector<Recipe> &keys, Whole head) {
  Vector<Waiting> line;
  for (Recipe &key : keys) line.push_back({.wait = {}, .key = std::move(key)});
  ::altered([&](const Clip &clip) {
    const Recipe key = keyed(clip.stock, clip);
    for (Waiting &one : line)
      if (one.key == key) one.wait = std::min(one.wait, ::waited(clip, head));
  });
  std::ranges::stable_sort(line, {}, &Waiting::wait);
  std::ranges::stable_partition(
    line, [](const Waiting &one) { return awaited(one.key); });
  for (Whole at = 0; at < keys.size(); ++at) keys[at] = std::move(line[at].key);
}
