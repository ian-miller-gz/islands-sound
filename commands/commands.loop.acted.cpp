// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../transport.hpp"
#include "commands.fire.hpp"

namespace {
using namespace SOUND;

struct Trial {
  Flag standing = false;
  Flag kept = false;
};

Trial trial;

}  // namespace

void SOUND::COMMANDS::LOOP::wrap(Flag on) {
  if (TRANSPORT::acting() && !::trial.standing)
    ::trial = {true, TRANSPORT::held().looping};
  TRANSPORT::loop(on);
}

void SOUND::COMMANDS::LOOP::restore() {
  if (!::trial.standing) return;
  ::trial.standing = false;
  TRANSPORT::loop(::trial.kept);
}

void SOUND::COMMANDS::LOOP::forget() { ::trial = {}; }
