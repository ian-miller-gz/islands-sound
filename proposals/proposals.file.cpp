// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <filesystem>
#include <format>
#include <iterator>

#include <common/platform/paths.hpp>

#include "proposals.internal.hpp"

namespace {
using namespace SOUND;
using PROPOSALS::Change;
namespace fs = std::filesystem;

constexpr STRING::Hot LEAF = "/islands/developer/";
constexpr STRING::Hot KEPT = "proposals.txt";
constexpr STRING::Hot NAMED = "proposals.{:%Y-%m-%d.%H%M%S}.txt";
constexpr STRING::Hot MINUTE = "{:%Y-%m-%d %H:%M} UTC";
constexpr STRING::Hot HEAD =
  "# Changes proposed to the interface of Sound.\n"
  "# Apply them to the sources: python3 tests/proposals.py <this file>\n";
constexpr Char GAP = ' ';

struct Field {
  STRING::Hot name = "";
  String Change::*held = nullptr;
};

constexpr Field FIELDS[] = {
  {"change", &Change::what},   {"dress", &Change::dress},
  {"id", &Change::id},         {"key", &Change::key},
  {"before", &Change::before}, {"after", &Change::after},
  {"where", &Change::where},   {"when", &Change::when}};

auto home() -> String {
  const String data = COMMON::PLATFORM::data();
  std::error_code slip;
  const String root =
    data.empty() ? fs::temp_directory_path(slip).string() : data;
  return root + ::LEAF;
}

void taken(Vector<Change> &changes, const String &line) {
  const String name = line.substr(0, line.find(::GAP));
  if (name == ::FIELDS[0].name) changes.emplace_back();
  if (changes.empty()) return;
  for (const Field &field : ::FIELDS)
    if (name == field.name && line.size() > name.size())
      changes.back().*field.held = line.substr(name.size() + 1);
}

auto now() -> std::chrono::sys_seconds {
  using namespace std::chrono;
  return floor<seconds>(system_clock::now());
}

}  // namespace

auto SOUND::PROPOSALS::stamped() -> String {
  return std::format(::MINUTE, ::now());
}

auto SOUND::PROPOSALS::read(const String &path) -> Vector<Change> {
  Vector<Change> changes;
  IO::STREAMS::Input in(path);
  String line;
  while (std::getline(in, line)) ::taken(changes, line);
  return changes;
}

auto SOUND::PROPOSALS::write(const String &path, const Vector<Change> &changes)
  -> Status {
  std::error_code slip;
  fs::create_directories(fs::path(path).parent_path(), slip);
  IO::STREAMS::Output out(path);
  if (!out) return 1;
  out << ::HEAD;
  for (const Change &change : changes) {
    out << "\n";
    for (const Field &field : ::FIELDS)
      if (const String &held = change.*field.held; !held.empty())
        out << field.name << ::GAP << held << "\n";
  }
  return 0;
}

auto SOUND::PROPOSALS::path() -> String { return ::home() + ::KEPT; }

auto SOUND::PROPOSALS::exported() -> String {
  const String path = ::home() + std::format(::NAMED, ::now());
  return write(path, held()) == 0 ? path : String();
}
