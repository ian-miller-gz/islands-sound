// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <sstream>

#include "session.doors.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot KEY = "presets";
constexpr char APART = '/';

FIELDS::Map kept;
Flag fetched = false;

auto held() -> FIELDS::Map & {
  if (!::fetched) SESSION::settled(::KEY, ::kept);
  ::fetched = true;
  return ::kept;
}

auto keyed(const String &plugin, const String &name) -> String {
  return plugin + ::APART + name;
}

}  // namespace

auto SOUND::SESSION::PRESETS::names(const String &plugin) -> Vector<String> {
  const String head = plugin + ::APART;
  Vector<String> names;
  for (const auto &[key, value] : ::held())
    if (key.starts_with(head)) names.push_back(key.substr(head.size()));
  std::ranges::sort(names);
  return names;
}

auto SOUND::SESSION::PRESETS::read(
  const String &plugin, const String &name, Vector<Float> &values) -> Flag {
  const auto at = ::held().find(::keyed(plugin, name));
  if (at == ::held().end()) return false;
  const String *run = std::get_if<String>(&at->second);
  if (run == nullptr) return false;
  std::istringstream said(*run);
  values.clear();
  for (Float value = 0.0f; said >> value;) values.push_back(value);
  return true;
}

void SOUND::SESSION::PRESETS::keep(
  const String &plugin, const String &name, const Vector<Float> &values) {
  String run;
  for (const Float value : values)
    run += (run.empty() ? "" : " ") + std::format("{}", value);
  ::held()[::keyed(plugin, name)] = FIELDS::Value{run};
  settle(::KEY, ::held());
}

auto SOUND::SESSION::PRESETS::drop(const String &plugin, const String &name)
  -> Flag {
  if (::held().erase(::keyed(plugin, name)) == 0) return false;
  settle(::KEY, ::held());
  return true;
}
