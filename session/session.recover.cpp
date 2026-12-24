// SPDX-License-Identifier: AGPL-3.0-or-later
#include <store.hpp>

#include "../journal.hpp"
#include "session.doors.hpp"
#include "session.recover.doors.hpp"
#include "session.recover.hpp"
#include "session.store.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::SESSION;

constexpr STRING::Hot UNNAMED = "unnamed";
constexpr STRING::Hot PRIMER = ".primed";
constexpr STRING::Hot NAMED = "=";

}  // namespace

auto SOUND::SESSION::keyed(const String &name) -> String {
  return name.empty() ? String(::UNNAMED) : ::NAMED + name;
}

auto SOUND::SESSION::owned(const String &name) -> String {
  return keyed(name) + RUNNING + JOURNAL::RUN::named();
}

void SOUND::SESSION::primed() {
  const STORE::Handle opened = store();
  if (opened.id == 0) return;
  FIELDS::Map row;
  if (STORE::get(opened, RECOVERY, ::PRIMER, row)) return;
  STORE::put(opened, RECOVERY, ::PRIMER, row);
}

auto SOUND::SESSION::recovered(const String &name) -> Flag {
  FIELDS::Map row;
  const STORE::Handle opened = store();
  return opened.id != 0 &&
         STORE::get(opened, RECOVERY, owned(name).c_str(), row);
}

auto SOUND::SESSION::recover(
  const String &name, const Setting &setting, const Arrangement &tracks,
  const Inventory &pool, const Graph &wiring, const Vector<Value> &values,
  const History &history) -> Flag {
  const STORE::Handle opened = store();
  if (opened.id == 0) return false;
  const Parts document = {tracks,  wiring, history,       pool,
                          setting, values, held().recents};
  return STORE::put(opened, RECOVERY, {{owned(name), written(document)}}) == 0;
}

auto SOUND::SESSION::restore(const String &name, const String &key)
  -> STRING::Hot {
  FIELDS::Map row;
  if (!STORE::get(store(), RECOVERY, key.c_str(), row)) return "no recovery";
  Session document;
  document.name = name;
  Vector<Husk> husks;
  taken(row, schemed(row), document, husks);
  adopted(husks, unspoken(row));
  adopt(document);
  return "";
}

void SOUND::SESSION::forget(const String &name) {
  if (recovered(name)) forgotten(owned(name));
}

void SOUND::SESSION::forgotten(const String &key) {
  STORE::erase(store(), RECOVERY, key.c_str());
}
