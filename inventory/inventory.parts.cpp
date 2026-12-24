// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <filesystem>
#include <format>
#include <fstream>
#include <regex>

#include "../journal.hpp"
#include "inventory.internal.hpp"

namespace {
using namespace SOUND;
namespace fs = std::filesystem;

constexpr STRING::Hot SUFFIX = ".part";

constexpr STRING::Hot NAMED =
  R"([A-Za-z0-9_-]{1,40}\.[0-9a-f]+\.[0-9]+\.wav\.([0-9a-f]{12}\.[0-9]+)\.part)";

constexpr STRING::Hot EXPORTED = R"(.+\.wav\.([0-9a-f]{12}\.[0-9]+)\.part)";

constexpr auto QUIET = std::chrono::minutes(1);

enum class State { UNKNOWN, CUT, WHOLE };

auto judged(const fs::path &path, Whole size) -> State {
  if (size == 0) return State::CUT;
  std::ifstream file(path, std::ios::binary);
  INVENTORY::RIFF::Shape shape;
  const Flag read = file && INVENTORY::RIFF::survey(file, shape);
  if (shape.declared == INVENTORY::RIFF::UNKNOWN) return State::UNKNOWN;
  if (shape.declared > shape.size) return State::CUT;
  return read ? State::WHOLE : State::UNKNOWN;
}

auto dead(const fs::directory_entry &entry, const std::regex &named) -> Flag {
  std::error_code slip;
  std::smatch parts;
  const String name = entry.path().filename().generic_string();
  if (!name.ends_with(::SUFFIX) || !std::regex_match(name, parts, named))
    return false;
  if (entry.symlink_status(slip).type() != fs::file_type::regular) return false;
  const auto written = entry.last_write_time(slip);
  return !slip && fs::file_time_type::clock::now() - written >= ::QUIET &&
         !JOURNAL::RUN::held(parts[1].str());
}

auto left(const fs::directory_entry &entry) -> State {
  static const std::regex named(::NAMED);
  if (!::dead(entry, named)) return State::UNKNOWN;
  std::error_code slip;
  const Whole size = entry.file_size(slip);
  return slip ? State::UNKNOWN : ::judged(entry.path(), size);
}

void named(const fs::path &part) {
  const fs::path path = part.parent_path() / part.stem().stem().stem();
  std::error_code slip;
  if (!JOURNAL::secure(part.string())) return;
  fs::create_hard_link(part, path, slip);
  if (!slip) return void(fs::remove(part, slip));
  if (fs::symlink_status(path, slip).type() == fs::file_type::not_found)
    fs::rename(part, path, slip);
}

}  // namespace

auto SOUND::INVENTORY::part(const String &path) -> String {
  return std::format("{}.{}{}", path, JOURNAL::RUN::named(), ::SUFFIX);
}

auto SOUND::INVENTORY::finished(const String &part, const String &path)
  -> Flag {
  std::error_code slip;
  if (JOURNAL::secure(part)) {
    fs::rename(part, path, slip);
    if (!slip) {
      JOURNAL::secure(fs::path(path).parent_path().string());
      return true;
    }
  }
  fs::remove(part, slip);
  return false;
}

void SOUND::INVENTORY::swept() {
  std::error_code slip;
  Vector<fs::path> gone, whole;
  for (fs::directory_iterator at(home(), slip), end; at != end;
       at.increment(slip)) {
    if (slip) break;
    const State state = ::left(*at);
    if (state == State::CUT) gone.push_back(at->path());
    if (state == State::WHOLE) whole.push_back(at->path());
  }
  for (const fs::path &path : gone) fs::remove(path, slip);
  for (const fs::path &path : whole) ::named(path);
}

void SOUND::INVENTORY::swept(const String &folder) {
  static const std::regex named(::EXPORTED);
  std::error_code slip;
  Vector<fs::path> gone;
  for (fs::directory_iterator at(folder, slip), end; !slip && at != end;
       at.increment(slip))
    if (::dead(*at, named)) gone.push_back(at->path());
  for (const fs::path &path : gone) fs::remove(path, slip);
}
