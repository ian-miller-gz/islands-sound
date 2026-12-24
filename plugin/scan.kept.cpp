// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <tuple>
#include <utility>

#include "../session.hpp"
#include "scan.internal.hpp"

namespace {
using namespace SOUND;
using PLUGIN::SCAN::Found;
using PLUGIN::SCAN::Report;

constexpr STRING::Hot KEY = "scan.found";
constexpr STRING::Hot HOMES = "homes";
constexpr STRING::Hot ROOTS = "roots";
constexpr STRING::Hot BUNDLES = "bundles";
constexpr STRING::Hot FILES = "files";
constexpr char LINE = '\n';

Report report;
Flag opened = false;

auto paths(const Vector<Found> &found, Flag bundled) -> Vector<String> {
  Vector<String> paths;
  for (const Found &one : found)
    if (one.bundled == bundled) paths.push_back(one.path);
  return paths;
}

auto lines(const Vector<String> &roots) -> FIELDS::Value {
  return SESSION::LISTS::joined(roots, ::LINE);
}

void listed(Vector<Found> &found, const Vector<String> &paths, Flag bundled) {
  for (const String &path : paths)
    found.push_back(
      {std::filesystem::path(path).stem().string(), path, bundled});
}

void stored() {
  SESSION::settle(
    ::KEY, FIELDS::Map{
             {::HOMES, ::lines(::report.homes)},
             {::ROOTS, ::lines(::report.roots)},
             {::BUNDLES, ::lines(::paths(::report.found, true))},
             {::FILES, ::lines(::paths(::report.found, false))}});
}

}  // namespace

auto SOUND::PLUGIN::SCAN::kept() -> Report & {
  if (std::exchange(::opened, true)) return ::report;
  FIELDS::Map row;
  if (!SESSION::settled(::KEY, row)) return ::report;
  ::report.known = true;
  ::report.homes = SESSION::LISTS::read(row, ::HOMES, ::LINE);
  ::report.roots = SESSION::LISTS::read(row, ::ROOTS, ::LINE);
  ::listed(::report.found, SESSION::LISTS::read(row, ::BUNDLES, ::LINE), true);
  ::listed(::report.found, SESSION::LISTS::read(row, ::FILES, ::LINE), false);
  std::ranges::sort(::report.found, before);
  return ::report;
}

auto SOUND::PLUGIN::SCAN::keep(Report &&walked) -> Flag {
  Report &held = kept();
  const Flag same = held.known && held.homes == walked.homes &&
                    held.roots == walked.roots && held.found == walked.found;
  walked.runs = held.runs + 1;
  held = std::move(walked);
  if (!same) ::stored();
  return !same;
}

auto SOUND::PLUGIN::SCAN::held() -> const Report & { return kept(); }

auto SOUND::PLUGIN::SCAN::before(const Found &one, const Found &two) -> Flag {
  return std::tie(one.name, one.path) < std::tie(two.name, two.path);
}
