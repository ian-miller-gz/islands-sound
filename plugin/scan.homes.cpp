// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <filesystem>

#include "../session.hpp"
#include "scan.internal.hpp"

namespace {
using namespace SOUND;
using Path = std::filesystem::path;

using PLUGIN::SCAN::Halt;

constexpr STRING::Hot LISTED = "VST3_PATH";
constexpr STRING::Hot STATED = "VST3_HOMES";

namespace VARIABLE {
constexpr STRING::Hot NONE = "";
constexpr STRING::Hot HOME = "HOME";
constexpr STRING::Hot COMMON = "COMMONPROGRAMFILES";
constexpr STRING::Hot LOCAL = "LOCALAPPDATA";
}  // namespace VARIABLE

namespace PLACE {
constexpr STRING::Hot NONE = "";
constexpr STRING::Hot USER = ".vst3";
constexpr STRING::Hot SYSTEM = "/usr/lib/vst3";
constexpr STRING::Hot LOCAL = "/usr/local/lib/vst3";
constexpr STRING::Hot LIBRARY = "/Library/Audio/Plug-Ins/VST3";
constexpr STRING::Hot AUDIO = "Library/Audio/Plug-Ins/VST3";
constexpr STRING::Hot FILES = "C:\\Program Files\\Common Files";
constexpr STRING::Hot COMMON = "VST3";
constexpr STRING::Hot PROGRAMS = "Programs\\Common\\VST3";
}  // namespace PLACE

struct Home {
  Whole platform;
  STRING::Hot variable, fallback, path;
};

constexpr Home HOMES[] = {
  {SR_POSIX, VARIABLE::HOME, PLACE::NONE, PLACE::USER},
  {SR_POSIX, VARIABLE::NONE, PLACE::NONE, PLACE::SYSTEM},
  {SR_POSIX, VARIABLE::NONE, PLACE::NONE, PLACE::LOCAL},
  {SR_POSIX, VARIABLE::NONE, PLACE::NONE, PLACE::LIBRARY},
  {SR_POSIX, VARIABLE::HOME, PLACE::NONE, PLACE::AUDIO},
  {SR_WINDOWS, VARIABLE::COMMON, PLACE::FILES, PLACE::COMMON},
  {SR_WINDOWS, VARIABLE::LOCAL, PLACE::NONE, PLACE::PROGRAMS},
};

void homed(Vector<String> &roots, const Home &home, const Halt &halted) {
  if (home.platform != SR_PLATFORM) return;
  if (*home.variable == '\0')
    return PLUGIN::SCAN::standing(roots, home.path, halted);
  STRING::Hot base = std::getenv(home.variable);
  if (base == nullptr) base = home.fallback;
  if (*base != '\0')
    PLUGIN::SCAN::standing(roots, (Path(base) / home.path).string(), halted);
}

void listed(Vector<String> &roots, STRING::Hot run, const Halt &halted) {
  for (const String &entry :
       SESSION::LISTS::split(run, PLUGIN::SCAN::SEPARATOR))
    PLUGIN::SCAN::standing(roots, entry, halted);
}

}  // namespace

void SOUND::PLUGIN::SCAN::standing(
  Vector<String> &roots, const String &root, const Halt &halted) {
  std::error_code error;
  if (halted.load() || !std::filesystem::is_directory(root, error)) return;
  if (std::ranges::find(roots, root) == roots.end()) roots.push_back(root);
}

auto SOUND::PLUGIN::SCAN::homes(const Halt &halted) -> Vector<String> {
  Vector<String> roots;
  if (STRING::Hot run = std::getenv(::LISTED)) ::listed(roots, run, halted);
  if (STRING::Hot run = std::getenv(::STATED)) {
    ::listed(roots, run, halted);
    return roots;
  }
  for (const Home &home : ::HOMES) ::homed(roots, home, halted);
  return roots;
}
