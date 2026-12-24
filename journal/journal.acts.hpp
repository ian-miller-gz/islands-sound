// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.hpp"

namespace SOUND::JOURNAL {

struct Act {
  enum Kind : Whole {
    FORGET,
    OPEN,
    ENTRY,
    CLOSE,
    KEEP,
    DROP,
    PART,
    RETIRE,
    SPARE
  };
  Whole kind = ENTRY;
  Opening opening;
  String entry;
  Whole from = 0;
  Whole number = 0;
  Whole marks[FEEDS] = {};
};

namespace ACTS {

void post(Act act);

auto next(Act &act) -> Flag;

}  // namespace ACTS

}  // namespace SOUND::JOURNAL
