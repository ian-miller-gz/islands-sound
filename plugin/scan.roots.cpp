// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <utility>

#include "../session.hpp"
#include "scan.hpp"

namespace {
using namespace SOUND;
using Path = std::filesystem::path;

constexpr STRING::Hot KEY = "scan.roots";
constexpr STRING::Hot FIELD = "roots";

Vector<String> roots;
Flag known = false;

auto taken() -> Vector<String> & {
  if (!std::exchange(::known, true))
    ::roots = SESSION::LISTS::kept(::KEY, ::FIELD, PLUGIN::SCAN::SEPARATOR);
  return ::roots;
}

void kept() {
  SESSION::LISTS::keep(::KEY, ::FIELD, ::roots, PLUGIN::SCAN::SEPARATOR);
}

auto normal(const String &path) -> String {
  std::error_code error;
  Path held = std::filesystem::absolute(path, error).lexically_normal();
  if (!held.has_filename()) held = held.parent_path();
  return held.string();
}

auto listed(const String &root) -> Flag {
  const Vector<String> &homes = PLUGIN::SCAN::held().homes;
  return std::ranges::find(homes, root) != homes.end() ||
         std::ranges::find(::taken(), root) != ::taken().end();
}

}  // namespace

auto SOUND::PLUGIN::SCAN::own() -> const Vector<String> & { return ::taken(); }

auto SOUND::PLUGIN::SCAN::add(const String &path) -> Flag {
  if (path.empty()) return false;
  const String root = ::normal(path);
  std::error_code error;
  if (::listed(root) || !std::filesystem::is_directory(root, error))
    return false;
  ::taken().push_back(root);
  ::kept();
  ask();
  return true;
}

auto SOUND::PLUGIN::SCAN::drop(Whole index) -> Flag {
  Vector<String> &held = ::taken();
  if (index >= held.size()) return false;
  held.erase(held.begin() + static_cast<Integer>(index));
  ::kept();
  ask();
  return true;
}
