// SPDX-License-Identifier: AGPL-3.0-or-later
#include "script.hpp"

namespace {
using namespace SOUND;

auto create(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  return new Flag{true};
}

void destroy(void *instance) { delete static_cast<Flag *>(instance); }

auto parameters(void *) -> Whole { return 0; }

const AUDIO::PLUGIN::Plug surface = {
  .create = create,
  .render = nullptr,
  .meter = nullptr,
  .destroy = destroy,
  .parameters = parameters,
  .name = nullptr,
  .reading = nullptr,
  .held = nullptr,
  .control = nullptr,
  .ins = {{AUDIO::PLUGIN::Port::LOGIC}},
  .outs = {}};

[[maybe_unused]] const Flag offered = PLUGIN::offer(
  {.name = SCRIPT::NAME, .type = PLUGIN::LOGIC, .surface = &surface});

}  // namespace
