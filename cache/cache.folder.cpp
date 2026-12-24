// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <cstdlib>
#include <format>
#include <regex>

#include <common/platform/selection.hpp>

#include "../journal.hpp"
#include "cache.internal.hpp"

namespace {
using namespace SOUND;
using CACHE::Bits;
using CACHE::Path;
namespace fs = std::filesystem;

constexpr STRING::Hot NAMED =
  R"([0-9a-f]{32}\.stretch(?:\.([0-9a-f]{12}\.[0-9]+)\.part)?)";
constexpr STRING::Hot SEAT = "{:016x}{:016x}.stretch";
constexpr STRING::Hot PART = "{}.{}.part";

constexpr auto QUIET = std::chrono::minutes(1);

struct Root {
  Whole platform;
  STRING::Hot variable, leaf;
};

constexpr Root ROOTS[] = {
  {SR_POSIX, "XDG_CACHE_HOME", "islands/stretched"},
  {SR_POSIX, "HOME", ".cache/islands/stretched"},
  {SR_WINDOWS, "XDG_CACHE_HOME", "islands/stretched"},
  {SR_WINDOWS, "LOCALAPPDATA", "islands-cache/stretched"},
};

auto rooted() -> Path {
  for (const Root &root : ::ROOTS) {
    if (root.platform != SR_PLATFORM) continue;
    const STRING::Hot base = std::getenv(root.variable);
    if (base != nullptr && Path(base).is_absolute())
      return Path(base) / root.leaf;
  }
  return {};
}

auto listed(Flag halves, Vector<String> *runs = nullptr)
  -> Vector<CACHE::Kept> {
  static const std::regex named(::NAMED);
  Vector<CACHE::Kept> found;
  std::error_code slip;
  if (!fs::is_directory(fs::symlink_status(CACHE::home(), slip))) return found;
  for (fs::directory_iterator at(CACHE::home(), slip), end; !slip && at != end;
       at.increment(slip)) {
    std::error_code gone;
    std::smatch parts;
    const String name = at->path().filename().generic_string();
    if (!std::regex_match(name, parts, named) || parts[1].matched != halves)
      continue;
    if (!fs::is_regular_file(at->symlink_status(gone))) continue;
    const Bits size = at->file_size(gone);
    const fs::file_time_type used = at->last_write_time(gone);
    if (gone) continue;
    found.push_back({.path = at->path(), .size = size, .used = used});
    if (runs != nullptr) runs->push_back(parts[1].str());
  }
  return found;
}

}  // namespace

auto SOUND::CACHE::home() -> const Path & {
  static const Path root = ::rooted();
  return root;
}

auto SOUND::CACHE::seated(const Key &key) -> Path {
  return home() / std::format(::SEAT, key.high, key.low);
}

auto SOUND::CACHE::part(const Key &key, const String &run) -> Path {
  return std::format(::PART, seated(key).generic_string(), run);
}

auto SOUND::CACHE::kept() -> Vector<Kept> { return ::listed(false); }

void SOUND::CACHE::swept() {
  Vector<String> runs;
  const Vector<Kept> halves = ::listed(true, &runs);
  const auto now = fs::file_time_type::clock::now();
  std::error_code slip;
  for (Whole at = 0; at < halves.size(); ++at)
    if (now - halves[at].used > ::QUIET && !JOURNAL::RUN::held(runs[at]))
      fs::remove(halves[at].path, slip);
}
