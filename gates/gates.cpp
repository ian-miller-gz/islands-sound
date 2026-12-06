// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "gates.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot TAKES[] = {"in", "a", "b"};
constexpr STRING::Hot GIVES = "out";

auto logic(STRING::Hot name) -> AUDIO::PLUGIN::Port {
  return {.kind = AUDIO::PLUGIN::Port::LOGIC, .name = name};
}

void turned(Float &op, const AUDIO::PLUGIN::Event &event) {
  if (event.kind != AUDIO::PLUGIN::Event::CONTROLLER) return;
  if (event.index != GATES::OP) return;
  op = std::clamp(event.value, GATES::SURFACE::LEAST, GATES::SURFACE::MOST);
}

auto answer(
  void *instance, const AUDIO::PLUGIN::Event *events, Whole count,
  AUDIO::PLUGIN::Event *, Whole) -> Whole {
  auto &op = *static_cast<Float *>(instance);
  for (Whole at = 0; at < count; ++at) ::turned(op, events[at]);
  return 0;
}

auto create(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  return new Float{GATES::SURFACE::RESTING};
}

void destroy(void *instance) { delete static_cast<Float *>(instance); }

const AUDIO::PLUGIN::Plug surface = {
  .create = create,
  .render = nullptr,
  .meter = nullptr,
  .destroy = destroy,
  .parameters = GATES::SURFACE::parameters,
  .name = GATES::SURFACE::name,
  .reading = GATES::SURFACE::reading,
  .held = GATES::SURFACE::held,
  .control = GATES::SURFACE::control,
  .ins =
    {::logic(TAKES[GATES::IN]), ::logic(TAKES[GATES::FIRST]),
     ::logic(TAKES[GATES::SECOND])},
  .outs = {::logic(GIVES)}};

[[maybe_unused]] const Flag offered = PLUGIN::offer(
  {.name = GATES::NAME,
   .type = PLUGIN::LOGIC,
   .surface = &surface,
   .answer = answer});

}  // namespace

auto SOUND::GATES::gate(const String &node) -> Flag {
  const Whole at = GRAPH::at(node);
  return at != NONE && GRAPH::held().nodes[at].plugin == NAME;
}
