// SPDX-License-Identifier: AGPL-3.0-or-later
#include <store.hpp>

#include "session.doors.hpp"
#include "session.store.internal.hpp"

using namespace SOUND::SESSION;

namespace {

constexpr STRING::Hot DATABASE = "sound3";
constexpr STRING::Hot TABLE = "sessions";

STORE::Handle database;
Whole arrived = 0;
String stamped;

void forward(const String &name, Whole schema, const SOUND::Session &document) {
  ::arrived = 0;
  if (schema >= SCHEMA) return;
  FIELDS::Map row = written(document);
  if (!::stamped.empty()) row[FIELD::STAMP] = ::stamped;
  STORE::put(store(), TABLE, name.c_str(), row);
  ::arrived = schema;
}

}  // namespace

auto SOUND::SESSION::store() -> STORE::Handle {
  if (::database.id != 0) return ::database;
  ::database = STORE::open(::DATABASE);
  if (STORE::GET::version(::database) != SCHEMA)
    STORE::SET::version(::database, SCHEMA);
  return ::database;
}

auto SOUND::SESSION::save(
  const String &name, const Setting &setting, const Arrangement &tracks,
  const Inventory &pool, const Graph &wiring, const Vector<Value> &values,
  const History &history) -> Flag {
  if (name.empty()) return false;
  const STORE::Handle opened = store();
  if (opened.id == 0) return false;
  Session document = {
    .name = name,
    .arrangement = tracks,
    .graph = wiring,
    .history = history,
    .inventory = pool,
    .setting = setting,
    .values = values,
    .recents = held().recents};
  FIELDS::Map row = written(document);
  const String minted = mint();
  row[FIELD::STAMP] = minted;
  if (STORE::put(opened, TABLE, {{name, row}}) != 0) return false;
  ::stamped = minted;
  adopt(document);
  return true;
}

auto SOUND::SESSION::open(const String &name) -> STRING::Hot {
  FIELDS::Map row;
  if (!STORE::get(store(), TABLE, name.c_str(), row)) return "no such session";
  const Whole schema = schemed(row);
  Session document;
  document.name = name;
  Vector<Husk> husks;
  taken(row, schema, document, husks);
  adopted(husks, unspoken(row));
  adopt(document);
  ::stamped = stamp(row);
  ::forward(name, schema, document);
  return "";
}

auto SOUND::SESSION::rewritten() -> Whole { return ::arrived; }

auto SOUND::SESSION::stale(const String &name) -> Flag {
  FIELDS::Map row;
  if (name != held().name || !STORE::get(store(), TABLE, name.c_str(), row))
    return false;
  return stamp(row) != ::stamped;
}

void SOUND::SESSION::close() {
  STORE::close(database);
  database = {};
}
