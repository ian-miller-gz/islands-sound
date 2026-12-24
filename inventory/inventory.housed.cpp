// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "inventory.internal.hpp"

namespace {
using namespace SOUND;
namespace fs = std::filesystem;

auto refused(const Take &take, const String &path) -> INVENTORY::Refusal {
  const std::uint64_t bytes =
    std::uint64_t(take.lanes[0].size()) * take.lanes.size() * sizeof(Float);
  if (bytes > INVENTORY::RIFF::LARGEST) return INVENTORY::Refusal::LONG;
  std::error_code slip;
  const fs::space_info room = fs::space(fs::path(path).parent_path(), slip);
  return !slip && room.available < bytes ? INVENTORY::Refusal::FULL
                                         : INVENTORY::Refusal::BARRED;
}

void kept(Take &take, const String &path, INVENTORY::Housed &told) {
  if (INVENTORY::whole(take)) return;
  take.path.clear();
  ++told.lost;
  told.why = ::refused(take, path);
}

void housed(Take &take, const String &path, INVENTORY::Housed &told) {
  if (!INVENTORY::filed(take, path)) return ::kept(take, path, told);
  if (!take.path.empty()) told.left.push_back(take.path);
  take.path = path;
}

}  // namespace

auto SOUND::INVENTORY::loose(const Stock &stock) -> Flag {
  const Take &take = stock.take;
  return stock.kind == KIND::AUDIO && take.path.empty() &&
         !take.lanes.empty() && !take.lanes[0].empty();
}

auto SOUND::INVENTORY::loose() -> Whole {
  return Whole(std::ranges::count_if(held().stocks, [](const Stock &stock) {
    return loose(stock);
  }));
}

auto SOUND::INVENTORY::house(const String &session, Flag follow) -> Housed {
  HOUSING::wait();
  Housed told;
  if (follow && !copied(session, told)) return told;
  for (Stock &stock : standing().stocks) {
    Take &take = stock.take;
    const Flag stays = !take.path.empty() && (!follow || !housed(take.path));
    if (stock.kind != KIND::AUDIO || stays || take.unread) continue;
    if (!take.lanes.empty() && !take.lanes[0].empty())
      ::housed(take, berth(session), told);
    else if (!take.path.empty())
      told.missed.push_back(take.path);
  }
  return told;
}
