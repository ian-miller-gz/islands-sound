// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "views.settings.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LINE = "{}: {}";

auto lines(const String &key, const String &value) -> Vector<String> {
  IO::STREAMS::Input in(VIEWS::KEPT::PATH);
  Vector<String> held;
  Flag found = false;
  String line, name, was;
  while (std::getline(in, line)) {
    const Flag ours = STRING::pair(line, name, was) && name == key;
    if (ours) line = std::format(::LINE, key, value);
    found = found || ours;
    held.push_back(line);
  }
  if (!found) held.push_back(std::format(::LINE, key, value));
  return held;
}

}  // namespace

auto SOUND::VIEWS::KEPT::get(STRING::Hot path, const String &key) -> String {
  IO::STREAMS::Input in(path);
  String line, name, value;
  while (std::getline(in, line))
    if (STRING::pair(line, name, value) && name == key) return value;
  return {};
}

auto SOUND::VIEWS::KEPT::get(const String &key) -> String {
  return get(PATH, key);
}

void SOUND::VIEWS::KEPT::put(const String &key, const String &value) {
  const Vector<String> held = ::lines(key, value);
  IO::STREAMS::Output out(PATH);
  if (!out) return;
  for (const String &line : held) out << line << "\n";
}
