// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "views.hpp"

namespace {
using namespace SOUND;

auto taken(const Vector<String> &names, const String &name, Whole self)
  -> Flag {
  for (Whole at = 0; at < names.size(); ++at)
    if (at != self && names[at] == name) return true;
  return false;
}

}  // namespace

auto SOUND::VIEWS::unique(
  const Vector<String> &names, const String &wanted, Whole self) -> String {
  if (!::taken(names, wanted, self)) return wanted;
  const auto digit = [](char letter) { return letter >= '0' && letter <= '9'; };
  String stem = wanted;
  while (!stem.empty() && digit(stem.back())) stem.pop_back();
  if (stem.empty()) stem = wanted;
  for (Whole count = 2;; ++count) {
    const String name = std::format("{}{}", stem, count);
    if (!::taken(names, name, self)) return name;
  }
}
