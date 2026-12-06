// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../graph.hpp"
#include "../views.hpp"
#include "commands.fire.hpp"
#include "commands.hooks.hpp"
#include "commands.quiet.hpp"

namespace {
using namespace SOUND;

const Vector<COMMANDS::Hook> HOOKS = {
  {nullptr, COMMANDS::QUIET::restore},       {nullptr, GRAPH::ACTED::restore},
  {nullptr, COMMANDS::LOOP::restore},        {nullptr, COMMANDS::released},
  {VIEWS::RECALL::take, VIEWS::RECALL::put}, {nullptr, VIEWS::TRIAL::restore},
  {nullptr, COMMANDS::GATED::forget},
};

Flag last = false;

void run(void (*edge)()) {
  if (edge != nullptr) edge();
}

}  // namespace

void SOUND::COMMANDS::watch(Flag playing) {
  if (playing == ::last) return;
  ::last = playing;
  for (const Hook &hook : ::HOOKS) ::run(playing ? hook.play : hook.stop);
}
