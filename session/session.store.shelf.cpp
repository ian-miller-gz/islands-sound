// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <format>
#include <store.hpp>

#include "session.doors.hpp"
#include "session.recover.doors.hpp"
#include "session.store.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::SESSION;

constexpr STRING::Hot TABLE = "sessions";
constexpr STRING::Hot FACES = "faces";
Whole minted = 0;

}  // namespace

auto SOUND::SESSION::names() -> Vector<String> {
  Vector<String> kept;
  for (const STORE::Row &row : STORE::scan(store(), ::TABLE))
    kept.push_back(row.key);
  std::sort(kept.begin(), kept.end());
  return kept;
}

auto SOUND::SESSION::exists(const String &name) -> Flag {
  FIELDS::Map row;
  return !name.empty() && STORE::get(store(), ::TABLE, name.c_str(), row);
}

auto SOUND::SESSION::takes(const String &name) -> Vector<String> {
  FIELDS::Map row;
  Vector<String> paths;
  if (!STORE::get(store(), ::TABLE, name.c_str(), row)) return paths;
  Session document;
  Vector<Husk> husks;
  taken(row, schemed(row), document, husks);
  for (const Stock &stock : document.inventory.stocks)
    if (!stock.take.path.empty()) paths.push_back(stock.take.path);
  return paths;
}

auto SOUND::SESSION::erase(const String &name) -> Flag {
  if (!exists(name)) return false;
  STORE::erase(store(), ::TABLE, name.c_str());
  STORE::erase(store(), ::FACES, name.c_str());
  part(name);
  for (const String &key : waiting(name)) forgotten(key);
  return !exists(name);
}

auto SOUND::SESSION::rename(const String &from, const String &to) -> Flag {
  FIELDS::Map row, face;
  if (to.empty() || exists(to)) return false;
  if (!STORE::get(store(), ::TABLE, from.c_str(), row)) return false;
  if (STORE::put(store(), ::TABLE, {{to, row}}) != 0) return false;
  if (STORE::get(store(), ::FACES, from.c_str(), face))
    STORE::put(store(), ::FACES, to.c_str(), face);
  moved(from, to);
  STORE::erase(store(), ::TABLE, from.c_str());
  STORE::erase(store(), ::FACES, from.c_str());
  if (held().name == from) retitle(to);
  return true;
}

auto SOUND::SESSION::stamp(const FIELDS::Map &row) -> String {
  const auto found = row.find(FIELD::STAMP);
  if (found == row.end()) return {};
  const String *held = std::get_if<String>(&found->second);
  return held == nullptr ? String() : *held;
}

auto SOUND::SESSION::mint() -> String {
  const auto now = std::chrono::system_clock::now().time_since_epoch();
  return std::format("{:x}.{}", now.count(), ++::minted);
}

void SOUND::SESSION::keep(const String &name, const FIELDS::Map &face) {
  if (name.empty()) return;
  STORE::put(store(), ::FACES, name.c_str(), face);
}

auto SOUND::SESSION::kept(const String &name, FIELDS::Map &face) -> Flag {
  return !name.empty() && STORE::get(store(), ::FACES, name.c_str(), face);
}
