// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <limits>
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
Vector<Recipe> firsts;

struct Wait {
  Flag passed = true;
  Whole frames = std::numeric_limits<Whole>::max();
  auto operator<=>(const Wait &) const = default;
};

struct Waiting {
  Wait wait;
  Recipe key;
};

auto waited(const Clip &clip, Whole head) -> Wait {
  if (clip.at + clip.frames <= head) return {true, clip.at};
  return {false, clip.at > head ? clip.at - head : 0};
}

template <typename Visit>
void altered(Visit visit) {
  const Whole stocks = INVENTORY::held().stocks.size();
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    for (const ARRANGEMENT::TRACK::Lane &lane : track.lanes) {
      if (lane.kind != KIND::AUDIO) continue;
      for (const Clip &clip : lane.clips)
        if (clip.stock < stocks && !neutral(clip)) visit(clip);
    }
}

}  // namespace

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
  ::firsts.clear();
  for (const Clip &clip : clips)
    if (!neutral(clip)) ::firsts.push_back(keyed(clip.stock, clip));
}

auto SOUND::TIMELINE::DERIVE::awaited(const Recipe &key) -> Flag {
  return std::ranges::contains(::firsts, key);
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
