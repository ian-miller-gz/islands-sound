// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "text.internal.hpp"

namespace {
using namespace SOUND;

auto shown(const String &key) -> Flag {
  const TEXT::Entry &entry = TEXT::held().entries.at(key);
  const Flag named = entry.kind == TEXT::NAME || entry.kind == TEXT::TOOLTIP;
  return named && !entry.string.empty() &&
         entry.string.find(TEXT::HOLE) == String::npos;
}

auto laid(GUI::Handle page) -> Flag {
  const Vector<String> &keys = TEXT::held().keys;
  const auto first = std::ranges::find_if(keys, ::shown);
  return first == keys.end() || !GUI::GET::text(page, first->c_str()).empty();
}

void written(GUI::Handle page, const String &key) {
  if (!::shown(key)) return;
  GUI::set(page, key.c_str(), GUI::Text{TEXT::held().entries.at(key).string});
}

}  // namespace

auto SOUND::TEXT::lay(GUI::Handle page) -> Flag {
  if (page == GUI::NONE || ::laid(page)) return false;
  for (const String &key : held().keys) ::written(page, key);
  return true;
}
