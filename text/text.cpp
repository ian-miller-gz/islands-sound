// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <string_view>

#include "text.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole WIDTH = std::string_view(TEXT::HOLE).size();

}  // namespace

auto SOUND::TEXT::held() -> Catalogue & {
  static Catalogue catalogue;
  return catalogue;
}

auto SOUND::TEXT::logger() -> LOGGER::Category & {
  return LOGGER::get(CATEGORY);
}

auto SOUND::TEXT::get(const String &key) -> String {
  Catalogue &catalogue = held();
  const auto found = catalogue.entries.find(key);
  if (found != catalogue.entries.end()) return found->second.string;
  if (catalogue.missed.insert(key).second)
    logger().error(std::format("text missing {}", key));
  return key;
}

auto SOUND::TEXT::fill(const String &key, const Vector<String> &parts)
  -> String {
  String text = get(key);
  Whole at = 0;
  for (const String &part : parts) {
    at = text.find(HOLE, at);
    if (at == String::npos) break;
    text.replace(at, ::WIDTH, part);
    at += part.size();
  }
  return text;
}

auto SOUND::TEXT::GET::kind(const String &key) -> Whole {
  const Map<String, Entry> &entries = held().entries;
  const auto found = entries.find(key);
  return found == entries.end() ? NONE : found->second.kind;
}

auto SOUND::TEXT::GET::keys(Whole kind) -> Vector<String> {
  Vector<String> chosen;
  std::ranges::copy_if(
    held().keys, std::back_inserter(chosen),
    [kind](const String &key) { return GET::kind(key) == kind; });
  return chosen;
}

auto SOUND::TEXT::GET::strings(std::span<const STRING::Hot> keys)
  -> Vector<String> {
  Vector<String> strings;
  for (const STRING::Hot key : keys) strings.push_back(get(key));
  return strings;
}
