// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.imported.hpp"

#include <filesystem>
#include <format>

#include "../commands.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../kind.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.song.hpp"
#include "commands.split.hpp"

namespace {
using namespace SOUND;
using COMMANDS::Answer;
using COMMANDS::Land;

constexpr STRING::Hot ACT = "import";
constexpr STRING::Hot PARTLY = ", damaged";
constexpr STRING::Hot ALONE = "no track";
constexpr STRING::Hot CROWDED = "no span";
constexpr STRING::Hot IMPORTED = "told.imported";
constexpr STRING::Hot DAMAGED = "told.audio.damaged";

auto refused(STRING::Hot why) -> Answer {
  return {std::format("{} refused: {}", ::ACT, why), why, false};
}

auto named(const String &path) -> String {
  const String stem = std::filesystem::path(path).stem().string();
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  for (const Stock &stock : stocks)
    if (stock.name == stem) return std::format("{}-{}", stem, stocks.size());
  return stem;
}

auto placed(const Land &seat, Whole stock, const String &name) -> Flag {
  const ARRANGEMENT::TRACK::LANE::Clip span = {
    .stock = stock,
    .at = seat.at,
    .from = 0,
    .frames = INVENTORY::length(INVENTORY::held().stocks[stock])};
  return !COMMANDS::SPLIT::lodged(
            ::ACT, std::format("{} {}", ::ACT, name),
            {{seat.track, seat.lane, NONE, span}}, {})
            .empty();
}

auto laid(const String &path, Land &seat) -> Answer {
  if (COMMANDS::SONG::named(path))
    return COMMANDS::SONG::imported(path, seat.at);
  const INVENTORY::Heard heard = INVENTORY::heard(path);
  if (heard.refusal[0] != '\0') return ::refused(heard.refusal);
  if (seat.track >= TIMELINE::held().tracks.size()) return ::refused(::ALONE);
  if (seat.lane == NONE) seat.lane = COMMANDS::landing(seat.track, KIND::AUDIO);
  if (seat.lane == NONE) return ::refused(::ALONE);
  const String name = ::named(path);
  Whole stock = NONE;
  const STRING::Hot why = INVENTORY::bring(name, path, stock);
  if (why[0] != '\0') return ::refused(why);
  if (!::placed(seat, stock, name)) return ::refused(::CROWDED);
  const Whole at = seat.at;
  seat.at += INVENTORY::length(INVENTORY::held().stocks[stock]);
  const Flag cut = INVENTORY::held().stocks[stock].take.cut;
  return {
    std::format(
      "imported {} on {} {} at {}{}", name, seat.track, seat.lane, at,
      cut ? ::PARTLY : ""),
    cut
      ? TEXT::fill(::DAMAGED, name)
      : TEXT::fill(::IMPORTED, name, TIMELINE::held().tracks[seat.track].name)};
}

}  // namespace

auto SOUND::COMMANDS::imported(const Vector<String> &paths, Land seat)
  -> Answer {
  Answer said;
  if (seat.at == NONE) seat.at = TRANSPORT::marker().position;
  HISTORY::begin();
  for (const String &path : paths) {
    const Answer told = ::laid(path, seat);
    if (said.done) said = told;
  }
  HISTORY::end();
  return said;
}
