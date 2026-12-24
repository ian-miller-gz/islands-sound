// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <string_view>

#include "text.internal.hpp"

namespace {
using namespace SOUND;

constexpr std::string_view HOLE = TEXT::HOLE;

auto holes(std::string_view string) -> Whole {
  Whole count = 0;
  for (Whole at = string.find(::HOLE); at != String::npos;
       at = string.find(::HOLE, at + ::HOLE.size()))
    count += 1;
  return count;
}

auto fits(std::string_view shown, std::string_view pattern) -> Flag {
  const Whole first = pattern.find(::HOLE);
  if (first == String::npos) return shown == pattern;
  if (pattern.size() == ::holes(pattern) * ::HOLE.size()) return false;
  if (!shown.starts_with(pattern.substr(0, first))) return false;
  Whole at = first;
  for (Whole hole = first; hole != String::npos;) {
    const Whole from = hole + ::HOLE.size();
    hole = pattern.find(::HOLE, from);
    const std::string_view piece = pattern.substr(from, hole - from);
    if (hole == String::npos)
      return shown.size() >= at + piece.size() && shown.ends_with(piece);
    at = shown.find(piece, at);
    if (at == String::npos) return false;
    at += piece.size();
  }
  return true;
}

auto takes(const TEXT::Entry &entry, const String &string) -> Flag {
  if (string.empty()) return entry.kind == TEXT::TOOLTIP;
  return ::holes(string) == ::holes(entry.authored);
}

}  // namespace

auto SOUND::TEXT::reword(const String &key, const String &string) -> Flag {
  Map<String, Entry> &entries = held().entries;
  const auto found = entries.find(key);
  if (found == entries.end() || !::takes(found->second, string)) return false;
  found->second.string = string;
  return true;
}

auto SOUND::TEXT::GET::authored(const String &key) -> String {
  const Map<String, Entry> &entries = held().entries;
  const auto found = entries.find(key);
  return found == entries.end() ? String() : found->second.authored;
}

auto SOUND::TEXT::GET::sources(const String &shown) -> Vector<String> {
  Vector<String> found;
  std::ranges::copy_if(
    held().keys, std::back_inserter(found), [&shown](const String &key) {
      return ::fits(shown, held().entries.at(key).string);
    });
  return found;
}
