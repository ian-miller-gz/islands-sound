// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../history.hpp"
#include "../inventory.hpp"
#include "../render.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../views.hpp"
#include "../commands.hpp"

namespace {
using namespace SOUND;
constexpr STRING::Hot PLAYING = "told.prune.playing";
constexpr STRING::Hot EMPTY = "told.prune.empty";
constexpr STRING::Hot PRUNED = "told.prune.done";
using Clip = ARRANGEMENT::TRACK::LANE::Clip;

template <typename Visit>
void each(Arrangement &tracks, Visit visit) {
  for (ARRANGEMENT::Track &track : tracks.tracks)
    for (ARRANGEMENT::TRACK::Lane &lane : track.lanes) {
      for (Clip &clip : lane.clips) visit(clip);
      for (Clip &clip : lane.outtakes) visit(clip);
    }
}

auto used(Arrangement tracks) -> Vector<Flag> {
  Vector<Flag> held(INVENTORY::held().stocks.size(), false);
  ::each(tracks, [&held](Clip &clip) {
    if (clip.stock < held.size()) held[clip.stock] = true;
  });
  return held;
}

void pruned(SHELL::Session &session) {
  session.print(std::format("unused {}", COMMANDS::unused()));
  if (session.arguments.size() > 1) session.print(COMMANDS::prune().line);
}

[[maybe_unused]] const Flag offered =
  COMMANDS::offer({{"unused", "", ::pruned}});

}  // namespace

auto SOUND::COMMANDS::unused() -> Whole {
  Whole count = 0;
  for (const Flag held : ::used(TIMELINE::held())) count += held ? 0 : 1;
  return count;
}

auto SOUND::COMMANDS::prune() -> Answer {
  if (TRANSPORT::marker().playing)
    return {"prune refused: transport playing", TEXT::get(::PLAYING), false};
  Arrangement tracks = TIMELINE::held();
  const Vector<Flag> held = ::used(tracks);
  Vector<Whole> seat(held.size(), NONE);
  Inventory kept;
  for (Whole stock = 0; stock < held.size(); ++stock) {
    if (!held[stock]) continue;
    seat[stock] = kept.stocks.size();
    kept.stocks.push_back(INVENTORY::held().stocks[stock]);
  }
  const Whole gone = held.size() - kept.stocks.size();
  if (gone == 0) return {"pruned 0 stocks", TEXT::get(::EMPTY)};
  ::each(tracks, [&seat](Clip &clip) {
    if (clip.stock < seat.size()) clip.stock = seat[clip.stock];
  });
  RENDER::VOICE::drop();
  TIMELINE::adopt(tracks);
  INVENTORY::adopt(kept);
  HISTORY::adopt({});
  VIEWS::ATTENTION::clear();
  RENDER::VOICE::claim();
  touch();
  return {std::format("pruned {} stocks", gone), TEXT::fill(::PRUNED, gone)};
}
