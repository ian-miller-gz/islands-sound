// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <ctime>
#include <format>
#include <store.hpp>

#include "../journal.hpp"
#include "session.doors.hpp"
#include "session.recover.doors.hpp"
#include "session.recover.hpp"
#include "session.store.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::SESSION;

constexpr STRING::Hot SPELLED = "%Y-%m-%d %H:%M";
constexpr Whole LONGEST = 32;
constexpr Whole HEX = 16;

auto carried(const String &from, const String &to) -> Flag {
  FIELDS::Map row;
  const STORE::Handle opened = store();
  if (!STORE::get(opened, RECOVERY, from.c_str(), row)) return false;
  if (STORE::put(opened, RECOVERY, {{to, row}}) != 0) return false;
  forgotten(from);
  return true;
}

auto vacant(const String &name) -> String {
  using namespace std::chrono;
  const auto now = system_clock::now().time_since_epoch();
  auto stamp = duration_cast<milliseconds>(now).count();
  FIELDS::Map row;
  String key;
  do key = std::format("{}{}{:012x}", keyed(name), APART, stamp++);
  while (STORE::get(store(), RECOVERY, key.c_str(), row));
  return key;
}

auto ended(const String &name) -> Vector<String> {
  const String bare = keyed(name), lead = bare + RUNNING;
  Vector<String> keys;
  for (const STORE::Row &row : STORE::scan(store(), RECOVERY)) {
    const Flag copied = row.key.starts_with(lead);
    if (
      row.key == bare || row.key == owned(name) ||
      (copied && !JOURNAL::RUN::held(row.key.substr(lead.size()))))
      keys.push_back(row.key);
  }
  std::ranges::sort(keys);
  return keys;
}

}  // namespace

void SOUND::SESSION::part(const String &name) {
  for (const String &key : ::ended(name)) ::carried(key, ::vacant(name));
}

auto SOUND::SESSION::waiting(const String &name) -> Vector<String> {
  Vector<String> keys;
  const String lead = keyed(name) + APART;
  for (const STORE::Row &row : STORE::scan(store(), RECOVERY))
    if (row.key.starts_with(lead)) keys.push_back(row.key);
  std::ranges::sort(keys, std::ranges::greater());
  return keys;
}

auto SOUND::SESSION::parted(const String &key) -> String {
  const Whole at = key.rfind(APART);
  if (at == String::npos) return {};
  const auto held = std::chrono::system_clock::time_point(
    std::chrono::milliseconds(std::stoull(key.substr(at + 1), nullptr, ::HEX)));
  const std::time_t seconds = std::chrono::system_clock::to_time_t(held);
  char line[::LONGEST] = {};
  std::strftime(line, ::LONGEST, ::SPELLED, std::localtime(&seconds));
  return line;
}

void SOUND::SESSION::moved(const String &from, const String &to) {
  Vector<String> keys = waiting(from);
  for (const String &key : ::ended(from)) keys.push_back(key);
  for (const String &key : keys)
    ::carried(key, keyed(to) + key.substr(keyed(from).size()));
}
