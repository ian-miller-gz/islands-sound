// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstddef>
#include <utility>

#include "proposals.internal.hpp"

namespace {
using namespace SOUND;
using PROPOSALS::Changes;
using PROPOSALS::ledger;

constexpr Whole DEEPEST = 200;

auto walked(Vector<Changes> &from, Vector<Changes> &onto) -> Flag {
  PROPOSALS::settle();
  if (from.empty()) return false;
  onto.push_back(std::exchange(ledger().changes, from.back()));
  from.pop_back();
  PROPOSALS::stirred();
  PROPOSALS::settle();
  return true;
}

}  // namespace

void SOUND::PROPOSALS::opened() {
  if (std::exchange(ledger().gesturing, true)) return;
  ledger().past.push_back(ledger().changes);
  if (ledger().past.size() > ::DEEPEST)
    ledger().past.erase(ledger().past.begin());
  ledger().future.clear();
}

void SOUND::PROPOSALS::stirred() {
  ledger().moved = true;
  ledger().count += 1;
}

auto SOUND::PROPOSALS::undo() -> Flag {
  return ::walked(ledger().past, ledger().future);
}

auto SOUND::PROPOSALS::redo() -> Flag {
  return ::walked(ledger().future, ledger().past);
}

void SOUND::PROPOSALS::restore(Whole row) {
  if (row >= ledger().changes.size()) return;
  settle();
  opened();
  ledger().changes.erase(ledger().changes.begin() + std::ptrdiff_t(row));
  stirred();
  settle();
}

void SOUND::PROPOSALS::restore() {
  if (ledger().changes.empty()) return;
  settle();
  opened();
  ledger().changes.clear();
  stirred();
  settle();
}
