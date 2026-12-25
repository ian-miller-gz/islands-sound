// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.await.seen.hpp"

#include <algorithm>
#include <filesystem>

#include "../inventory.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;
using COMMANDS::AWAIT::Seen;

auto placed(const TIMELINE::Placed &at) -> const Clip * {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (at.track >= tracks.size() || at.lane >= tracks[at.track].lanes.size())
    return nullptr;
  const Vector<Clip> &clips = tracks[at.track].lanes[at.lane].clips;
  return at.clip < clips.size() ? &clips[at.clip] : nullptr;
}

auto same(const Clip &one, const Clip &other) -> Flag {
  const auto faded = [](const auto &west, const auto &east) {
    return west.frames == east.frames && west.shape == east.shape;
  };
  const auto tuned = [](const auto &west, const auto &east) {
    return west.at == east.at && west.frames == east.frames &&
           west.cents == east.cents;
  };
  return one.stock == other.stock && one.at == other.at &&
         one.from == other.from && one.frames == other.frames &&
         faded(one.in, other.in) && faded(one.out, other.out) &&
         one.ratio == other.ratio && one.cents == other.cents &&
         std::ranges::equal(one.tunes, other.tunes, tuned);
}

auto rooted() -> Vector<String> {
  Vector<String> roots;
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    roots.push_back(track.root);
  return roots;
}

auto empty(const Take &take) -> Flag {
  return take.lanes.empty() || take.lanes[0].empty();
}

auto bared(const Clip &clip) -> Flag {
  if (clip.stock >= INVENTORY::held().stocks.size()) return false;
  if (INVENTORY::missing(clip.stock)) return true;
  const Take *take = TIMELINE::derived(clip.stock, clip).take;
  return take != nullptr && ::empty(*take) &&
         !::empty(INVENTORY::held().stocks[clip.stock].take);
}

}  // namespace

auto SOUND::COMMANDS::AWAIT::seen(const Vector<TIMELINE::Placed> &clips)
  -> Seen {
  Seen now = {.rows = {}, .roots = ::rooted()};
  for (const TIMELINE::Placed &at : clips)
    if (const Clip *clip = ::placed(at); clip != nullptr)
      now.rows.push_back({at, *clip, INVENTORY::edited(clip->stock)});
  return now;
}

auto SOUND::COMMANDS::AWAIT::unmoved(const Seen &was) -> Flag {
  const Vector<String> roots = ::rooted();
  if (roots.size() < was.roots.size()) return false;
  if (!std::equal(was.roots.begin(), was.roots.end(), roots.begin()))
    return false;
  return std::ranges::all_of(was.rows, [](const Seen::Row &row) {
    const Clip *now = ::placed(row.at);
    return now != nullptr && ::same(*now, row.clip) &&
           INVENTORY::edited(now->stock) == row.edited;
  });
}

auto SOUND::COMMANDS::AWAIT::lost(const Vector<TIMELINE::Placed> &clips)
  -> String {
  for (const TIMELINE::Placed &at : clips)
    if (const Clip *clip = ::placed(at);
        clip != nullptr && INVENTORY::missing(clip->stock))
      return std::filesystem::path(
               INVENTORY::held().stocks[clip->stock].take.path)
        .filename()
        .string();
  return {};
}

auto SOUND::COMMANDS::AWAIT::bare(const Vector<TIMELINE::Placed> &clips)
  -> Flag {
  return std::ranges::any_of(clips, [](const TIMELINE::Placed &at) {
    const Clip *clip = ::placed(at);
    return clip != nullptr && ::bared(*clip);
  });
}

auto SOUND::COMMANDS::AWAIT::stand(
  const Vector<TIMELINE::Placed> &clips, Flag complete) -> Flag {
  Flag all = !complete || TIMELINE::READING::settled();
  for (const TIMELINE::Placed &at : clips)
    if (const Clip *clip = ::placed(at); clip != nullptr)
      all = !TIMELINE::derived(clip->stock, *clip).pending && all;
  return all;
}

auto SOUND::COMMANDS::AWAIT::song(const Vector<TIMELINE::Placed> &only)
  -> Vector<TIMELINE::Placed> {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Vector<TIMELINE::Placed> run;
  for (Whole track = 0; track < tracks.size(); ++track)
    for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane) {
      const ARRANGEMENT::TRACK::Lane &stood = tracks[track].lanes[lane];
      if (stood.kind != KIND::AUDIO || tracks[track].root.empty()) continue;
      for (Whole clip = 0; clip < stood.clips.size(); ++clip)
        if (const TIMELINE::Placed at{track, lane, clip};
            only.empty() || std::ranges::contains(only, at))
          run.push_back(at);
    }
  return run;
}
