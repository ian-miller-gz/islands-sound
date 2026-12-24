// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../control.hpp"
#include "../diagnosis.hpp"
#include "../inventory.hpp"
#include "../journal.hpp"
#include "../session.hpp"
#include "../commands.hpp"
#include "commands.export.hpp"
#include "commands.session.hpp"

namespace {
using namespace SOUND;

Flag stood = false, discarded = false, lacking = false;

auto unwritten() -> Flag { return ::lacking && INVENTORY::loose() != 0; }

}  // namespace

void SOUND::COMMANDS::LEAVING::settled(Flag lacks) {
  ::stood = true;
  ::discarded = false;
  ::lacking = lacks;
}

auto SOUND::COMMANDS::unbacked() -> Flag {
  const CONTROL::Reel reel = CONTROL::reel();
  return (reel.taking || reel.closing) &&
         JOURNAL::GET::fault() != JOURNAL::Fault::NONE;
}

void SOUND::COMMANDS::discard() { ::discarded = true; }

void SOUND::COMMANDS::leaving() {
  EXPORTS::cancel(true);
  CONTROL::part();
  DIAGNOSIS::close();
  AWAIT::cancel();
  AWAIT::told();
  if (!::stood) return;
  owed();
  SESSION::forget(SESSION::held().name);
  orphaned();
  ::unwritten() ? JOURNAL::spare() : JOURNAL::retire();
}

void SOUND::COMMANDS::closing() {
  if (!::stood || ::discarded || !dirty()) return leaving();
  EXPORTS::cancel(true);
  owed();
  if (!secured()) checkpointed();
}
