// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "proposals.hpp"

namespace SOUND::PROPOSALS {

using Changes = Vector<Change>;

struct Ledger {
  Changes changes;
  Vector<Changes> past, future;
  Flag gesturing = false, moved = false;
  Whole count = 0;
};

auto ledger() -> Ledger &;

void opened();

void stirred();

auto stamped() -> String;

auto read(const String &path) -> Vector<Change>;

auto write(const String &path, const Vector<Change> &changes) -> Status;

}  // namespace SOUND::PROPOSALS
