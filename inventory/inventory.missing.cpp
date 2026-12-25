// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../inventory.hpp"

namespace {
using namespace SOUND;
using Path = std::filesystem::path;
}  // namespace

auto SOUND::INVENTORY::missing(Whole stock) -> Flag {
  const Vector<Stock> &stocks = held().stocks;
  if (stock >= stocks.size() || stocks[stock].kind != KIND::AUDIO) return false;
  const auto &take = stocks[stock].take;
  return !take.unread && !take.path.empty() &&
         (take.lanes.empty() || take.lanes[0].empty());
}

auto SOUND::INVENTORY::found(Whole stock, const String &path) -> STRING::Hot {
  const STRING::Hot why = take(stock, path);
  if (why[0] != '\0') return why;
  const Path folder = Path(path).parent_path();
  for (Whole other = 0; other < held().stocks.size(); ++other) {
    if (!missing(other)) continue;
    const Path beside =
      folder / Path(held().stocks[other].take.path).filename();
    std::error_code error;
    if (std::filesystem::is_regular_file(beside, error))
      take(other, beside.string());
  }
  return why;
}
