// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>
#include <filesystem>

#include "commands.song.hpp"

namespace {

constexpr STRING::Hot SUFFIXES[] = {".mid", ".midi", ".smf", ".kar"};

}  // namespace

auto SOUND::COMMANDS::SONG::named(const String &path) -> Flag {
  String suffix = std::filesystem::path(path).extension().string();
  std::ranges::transform(suffix, suffix.begin(), [](unsigned char letter) {
    return static_cast<Char>(std::tolower(letter));
  });
  return std::ranges::contains(::SUFFIXES, suffix);
}
