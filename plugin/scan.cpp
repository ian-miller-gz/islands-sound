// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "scan.internal.hpp"

namespace {
using namespace SOUND;
using PLUGIN::SCAN::Found;
using Entry = std::filesystem::directory_entry;
using Walk = std::filesystem::recursive_directory_iterator;

constexpr int DEEPEST = 2;
constexpr auto LENIENT =
  std::filesystem::directory_options::skip_permission_denied;

auto named(const Entry &entry) -> Flag {
  return entry.path().extension() == PLUGIN::SCAN::EXTENSION;
}

void add(Vector<Found> &found, const Entry &entry) try {
  std::error_code error;
  found.push_back(
    {entry.path().stem().string(), entry.path().string(),
     entry.is_directory(error)});
} catch (const std::system_error &) {
}

void walked(
  const String &root, Vector<Found> &found, const PLUGIN::SCAN::Halt &halted) {
  std::error_code error;
  Walk at(root, ::LENIENT, error), end;
  for (; !error && at != end && !halted.load(); at.increment(error)) {
    const Flag plug = ::named(*at);
    if (plug) ::add(found, *at);
    if (plug || at.depth() >= ::DEEPEST) at.disable_recursion_pending();
  }
}

}  // namespace

auto SOUND::PLUGIN::SCAN::walk(const Vector<String> &own, const Halt &halted)
  -> Report {
  Report report = {.homes = homes(halted), .known = true};
  report.roots = report.homes;
  for (const String &root : own) standing(report.roots, root, halted);
  for (const String &root : report.roots) ::walked(root, report.found, halted);
  std::ranges::sort(report.found, before);
  return report;
}
