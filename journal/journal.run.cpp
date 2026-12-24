// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <filesystem>
#include <format>
#include <utility>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::JOURNAL;
namespace fs = std::filesystem;

constexpr STRING::Hot LEAF = "/islands/runs";
constexpr STRING::Hot SUFFIX = ".run";
constexpr Whole TRIES = 64;

constexpr auto YOUNG = std::chrono::minutes(1);

String name;
DISK::Handle handle = DISK::NONE;

auto seated(const String &run) -> String {
  return home(::LEAF) + "/" + run + ::SUFFIX;
}

void swept() {
  std::error_code slip;
  Vector<fs::path> gone;
  for (fs::directory_iterator at(home(::LEAF), slip), end; at != end;
       at.increment(slip)) {
    if (slip) break;
    const auto made = at->last_write_time(slip);
    const Flag old = !slip && fs::file_time_type::clock::now() - made > ::YOUNG;
    if (old && !DISK::held(at->path().generic_string()))
      gone.push_back(at->path());
  }
  for (const fs::path &path : gone) fs::remove(path, slip);
}

}  // namespace

auto SOUND::JOURNAL::RUN::named() -> const String & {
  if (!::name.empty()) return ::name;
  using namespace std::chrono;
  const auto now = system_clock::now().time_since_epoch();
  const Whole stamp = Whole(duration_cast<milliseconds>(now).count());
  std::error_code slip;
  fs::create_directories(home(::LEAF), slip);
  ::swept();
  for (Whole tries = 0; tries < ::TRIES && ::handle == DISK::NONE; ++tries) {
    ::name = std::format("{:012x}.{}", stamp, tries);
    DISK::Outcome outcome = DISK::Outcome::WELL;
    ::handle = DISK::open(::seated(::name), outcome);
  }
  return ::name;
}

auto SOUND::JOURNAL::RUN::held(const String &run) -> Flag {
  const String path = ::seated(run);
  std::error_code slip;
  return fs::exists(path, slip) && DISK::held(path);
}

void SOUND::JOURNAL::RUN::shut() {
  const String gone = std::exchange(::name, {});
  if (::handle == DISK::NONE) return;
  DISK::close(std::exchange(::handle, DISK::NONE));
  std::error_code slip;
  fs::remove(::seated(gone), slip);
}
