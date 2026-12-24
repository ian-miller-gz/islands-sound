// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "proposals.internal.hpp"

namespace {
using namespace SOUND;
using PROPOSALS::Change;

using PROPOSALS::Changes;
using PROPOSALS::ledger;

auto placed(const Change &change) -> Changes::iterator {
  return std::ranges::find_if(ledger().changes, [&change](const Change &held) {
    return held.matches(change);
  });
}

}  // namespace

auto SOUND::PROPOSALS::Change::matches(const Change &other) const -> Flag {
  return what == other.what && dress == other.dress && id == other.id &&
         key == other.key;
}

auto SOUND::PROPOSALS::ledger() -> Ledger & {
  static Ledger held;
  return held;
}

auto SOUND::PROPOSALS::held() -> const Vector<Change> & {
  return ledger().changes;
}

auto SOUND::PROPOSALS::found(const Change &change) -> const Change * {
  const auto at = ::placed(change);
  return at == ledger().changes.end() ? nullptr : &*at;
}

void SOUND::PROPOSALS::propose(const Change &change) {
  const auto at = ::placed(change);
  const Flag fresh = at == ledger().changes.end();
  if (change.after == (fresh ? change.before : at->after)) return;
  opened();
  if (fresh)
    ledger().changes.push_back(change);
  else if (change.after == at->before)
    ledger().changes.erase(at);
  else
    at->after = change.after;
  if (const auto now = ::placed(change); now != ledger().changes.end())
    now->when = stamped();
  stirred();
}

void SOUND::PROPOSALS::settle() {
  ledger().gesturing = false;
  if (std::exchange(ledger().moved, false)) write(path(), ledger().changes);
}

auto SOUND::PROPOSALS::stamp() -> Whole { return ledger().count; }

void SOUND::PROPOSALS::open() {
  ledger().changes = read(path());
  ledger().past.clear();
  ledger().future.clear();
  ledger().count += 1;
}
