// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.disk.hpp"

#include "../commands.hpp"
#include "../decode.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>

namespace {
using namespace SOUND;
using Path = std::filesystem::path;

constexpr STRING::Hot MUSIC = "XDG_MUSIC_DIR";
constexpr STRING::Hot HOMES[] = {"HOME", "USERPROFILE"};
constexpr STRING::Hot SHELF = "Music";
constexpr STRING::Hot EXTENSION = ".wav";
constexpr char HIDDEN = '.';

auto waved(const Path &file) -> Flag {
  String extension = file.extension().string();
  for (char &letter : extension)
    letter = char(std::tolower(static_cast<unsigned char>(letter)));
  return extension == ::EXTENSION || DECODE::named(file.string()) ||
         COMMANDS::SONG::named(file.string());
}

void filed(
  const std::filesystem::directory_entry &entry, VIEWS::DISK::Folder &held) {
  std::error_code kind;
  const String name = entry.path().filename().string();
  if (name.empty() || name.front() == ::HIDDEN) return;
  if (entry.is_directory(kind)) return held.folders.push_back(name);
  if (::waved(entry.path())) held.waves.push_back(name);
}

}  // namespace

auto SOUND::VIEWS::DISK::home() -> String {
  for (const STRING::Hot name : ::HOMES)
    if (const char *home = std::getenv(name)) return home;
  return {};
}

auto SOUND::VIEWS::DISK::music() -> String {
  if (const char *music = std::getenv(::MUSIC)) return music;
  const String own = home();
  std::error_code error;
  const Path shelf = Path(own) / ::SHELF;
  return std::filesystem::is_directory(shelf, error) ? shelf.string() : own;
}

auto SOUND::VIEWS::DISK::read(const String &path) -> Folder {
  Folder held;
  std::error_code error;
  std::filesystem::directory_iterator at(path, error), end;
  held.readable = !error;
  for (; !error && at != end; at.increment(error)) ::filed(*at, held);
  std::ranges::sort(held.folders);
  std::ranges::sort(held.waves);
  return held;
}
