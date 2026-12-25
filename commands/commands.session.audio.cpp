// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <format>

#include "../inventory.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "../commands.hpp"
#include "commands.session.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ABSENT = "told.audio.missing";
constexpr STRING::Hot DAMAGED = "told.audio.damaged";
constexpr STRING::Hot ABSENTEES = "told.audio.missing.several";

auto leaf(const String &path) -> String {
  return std::filesystem::path(path).filename().string();
}

Flag owing = false;

auto taken(Whole stock, const String &path) -> STRING::Hot {
  return TIMELINE::DERIVE::deferred() ? INVENTORY::postponed(stock)
                                      : INVENTORY::take(stock, path);
}

auto lacked() -> Vector<String> {
  Vector<String> paths;
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  for (Whole stock = 0; stock < stocks.size(); ++stock)
    if (INVENTORY::missing(stock)) paths.push_back(stocks[stock].take.path);
  return paths;
}

auto cut() -> String {
  for (const Stock &stock : INVENTORY::held().stocks)
    if (stock.take.cut) return stock.take.path;
  return {};
}

}  // namespace

auto SOUND::COMMANDS::absented(
  const Vector<String> &missing, const String &notice) -> String {
  ::owing = TIMELINE::READING::pending() != 0;
  if (::owing) return notice;
  if (const String path = ::cut(); missing.empty() && !path.empty())
    return TEXT::fill(::DAMAGED, ::leaf(path));
  if (missing.empty()) return notice;
  if (missing.size() == 1) return TEXT::fill(::ABSENT, ::leaf(missing.front()));
  return TEXT::fill(::ABSENTEES, missing.size(), ::leaf(missing.front()));
}

auto SOUND::COMMANDS::absented() -> String {
  if (!::owing || TIMELINE::READING::pending() != 0) return {};
  return absented(::lacked(), {});
}

auto SOUND::COMMANDS::reread(SHELL::Session &told) -> Vector<String> {
  Vector<String> missing;
  for (Whole index = 0; index < INVENTORY::held().stocks.size(); ++index) {
    const Stock &stock = INVENTORY::held().stocks[index];
    if (stock.kind != KIND::AUDIO || stock.take.path.empty()) continue;
    const String path = stock.take.path;
    const STRING::Hot refused = ::taken(index, path);
    if (refused[0] == '\0') continue;
    missing.push_back(path);
    told.print(
      std::format("take refused: {} {} {}", stock.name, path, refused));
  }
  return missing;
}
