// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "text.internal.hpp"

namespace {
using namespace SOUND;

constexpr Char GAP = ' ';

auto kinded(const String &spelled) -> Whole {
  const auto found = std::ranges::find(TEXT::KINDS, spelled);
  if (found == std::end(TEXT::KINDS)) return TEXT::NONE;
  return static_cast<Whole>(std::distance(std::begin(TEXT::KINDS), found));
}

auto parsed(const String &line) -> TEXT::Entry {
  const Whole first = line.find(::GAP);
  if (first == 0 || first == String::npos) return {};
  const Whole second = std::min(line.find(::GAP, first + 1), line.size());
  const String string =
    second == line.size() ? String() : line.substr(second + 1);
  return {::kinded(line.substr(first + 1, second - first - 1)), string};
}

auto valid(const TEXT::Entry &entry) -> Flag {
  if (entry.kind == TEXT::NONE) return false;
  return entry.kind == TEXT::TOOLTIP || !entry.string.empty();
}

void entered(TEXT::Catalogue &held, const String &line) {
  if (line.empty()) return;
  const TEXT::Entry entry = ::parsed(line);
  if (!::valid(entry))
    return TEXT::logger().error(std::format("text malformed {}", line));
  const String key = line.substr(0, line.find(::GAP));
  if (held.entries.contains(key))
    return TEXT::logger().error(std::format("text twice {}", key));
  held.entries[key] = {entry.kind, entry.string, entry.string};
  held.keys.push_back(key);
}

}  // namespace

auto SOUND::TEXT::open(STRING::Hot assets) -> Status {
  close();
  const String path = String(assets) + CATALOGUE;
  IO::STREAMS::Input in(path);
  if (!in) {
    logger().error(std::format("text absent {}", path));
    return 1;
  }
  String line;
  while (std::getline(in, line)) ::entered(held(), line);
  return 0;
}

void SOUND::TEXT::close() { held() = {}; }
