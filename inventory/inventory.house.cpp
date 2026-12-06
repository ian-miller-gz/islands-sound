// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <filesystem>
#include <format>

#include <common/platform/paths.hpp>

#include "inventory.internal.hpp"

namespace {
using namespace SOUND;
namespace fs = std::filesystem;

constexpr STRING::Hot LEAF = "/islands/takes";
constexpr STRING::Hot UNNAMED = "unnamed";
constexpr STRING::Hot SUFFIX = ".wav";
constexpr Whole STEM = 40;

Whole minted = 0;

auto home() -> String {
  const String data = COMMON::PLATFORM::data();
  std::error_code slip;
  const String root =
    data.empty() ? fs::temp_directory_path(slip).string() : data;
  return root + LEAF;
}

auto stem(const String &session) -> String {
  String plain = session.empty() ? String(::UNNAMED) : session;
  for (char &letter : plain) {
    const Flag kept = (letter >= 'a' && letter <= 'z') ||
                      (letter >= 'A' && letter <= 'Z') ||
                      (letter >= '0' && letter <= '9') || letter == '-';
    if (!kept) letter = '_';
  }
  return plain.substr(0, ::STEM);
}

auto berth(const String &session) -> String {
  using namespace std::chrono;
  const auto now = system_clock::now().time_since_epoch();
  const Whole stamp = Whole(duration_cast<milliseconds>(now).count());
  std::error_code slip;
  fs::create_directories(::home(), slip);
  String path;
  do
    path = std::format(
      "{}/{}.{:x}.{}{}", ::home(), ::stem(session), stamp, ++::minted,
      ::SUFFIX);
  while (fs::exists(path, slip));
  return path;
}

}  // namespace

auto SOUND::INVENTORY::housed(const String &path) -> Flag {
  return !path.empty() && path.starts_with(::home() + "/");
}

auto SOUND::INVENTORY::owned(const String &path) -> Flag {
  if (!housed(path) || !path.ends_with(::SUFFIX)) return false;
  Whole at = path.size() - String(::SUFFIX).size();
  while (at > 0 && path[at - 1] >= '0' && path[at - 1] <= '9') --at;
  return at > 0 && path[at - 1] == '.';
}

auto SOUND::INVENTORY::house(const String &session, Flag follow) -> Housed {
  Housed told;
  for (Stock &stock : standing().stocks) {
    Take &take = stock.take;
    if (stock.kind != KIND::AUDIO || take.lanes.empty() || take.lanes[0].empty())
      continue;
    const Flag stays = !follow || !housed(take.path);
    if (!take.path.empty() && stays) continue;
    const String path = ::berth(session);
    if (!RIFF::write(path, RATE, take.lanes, true)) {
      ++told.lost;
      continue;
    }
    if (!take.path.empty()) told.left.push_back(take.path);
    take.path = path;
  }
  return told;
}
