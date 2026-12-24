// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>

#include "session.doors.hpp"
#include "session.store.internal.hpp"

namespace {

constexpr STRING::Hot TABLE = "sessions";
constexpr Integer BASE = 16;

}  // namespace

auto SOUND::SESSION::latest() -> String {
  String name;
  unsigned long long last = 0;
  for (const STORE::Row &row : STORE::scan(store(), ::TABLE)) {
    const unsigned long long at =
      std::strtoull(stamp(row.fields).c_str(), nullptr, ::BASE);
    if (!name.empty() && at <= last) continue;
    name = row.key;
    last = at;
  }
  return name;
}
