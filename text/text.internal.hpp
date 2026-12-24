// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <unordered_set>

#include <logger.hpp>

#include "text.hpp"

namespace SOUND::TEXT {

constexpr STRING::Hot CATEGORY = "~/sound/text";

struct Entry {
  Whole kind = NONE;
  String string;
  String authored;
};

struct Catalogue {
  Map<String, Entry> entries;
  Vector<String> keys;
  std::unordered_set<String> missed;
};

auto held() -> Catalogue &;

auto logger() -> LOGGER::Category &;

}  // namespace SOUND::TEXT
