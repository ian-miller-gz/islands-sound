// SPDX-License-Identifier: AGPL-3.0-or-later
#include <store.hpp>

#include "session.doors.hpp"
#include "session.recover.doors.hpp"
#include "session.recover.hpp"
#include "session.store.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::SESSION;

void named(const FIELDS::Map &row, Vector<String> &paths) {
  Session document;
  Vector<Husk> husks;
  taken(row, schemed(row), document, husks);
  for (const Stock &stock : document.inventory.stocks)
    if (!stock.take.path.empty()) paths.push_back(stock.take.path);
}

}  // namespace

auto SOUND::SESSION::recoverable() -> Vector<String> {
  Vector<String> paths;
  for (const STORE::Row &row : STORE::scan(store(), RECOVERY))
    ::named(row.fields, paths);
  return paths;
}
