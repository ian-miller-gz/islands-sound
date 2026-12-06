// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "midiin.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MIDIIN;

auto create(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  return new Midiin{};
}

void destroy(void *instance) { delete static_cast<Midiin *>(instance); }

void render(
  void *instance, AUDIO::PLUGIN::Sample *const *, Whole,
  const AUDIO::PLUGIN::Event *events, Whole count) {
  auto &in = *static_cast<Midiin *>(instance);
  for (Whole at = 0; at < count; ++at)
    if (
      events[at].kind == AUDIO::PLUGIN::Event::CONTROLLER &&
      events[at].index == CHANNEL)
      in.channel = std::clamp(events[at].value, 0.0f, Float(MIDIIN::CHANNELS));
}

auto parameters(void *) -> Whole { return CHANNEL + 1; }

auto name(void *, Whole index) -> String {
  return index == CHANNEL ? String(LABEL::CHANNEL) : String();
}

auto reading(void *instance, Whole) -> String {
  return said(Whole(static_cast<Midiin *>(instance)->channel));
}

auto held(void *instance, Whole) -> Float {
  return static_cast<Midiin *>(instance)->channel;
}

auto control(void *, Whole index, AUDIO::PLUGIN::Control &out) -> Flag {
  if (index != CHANNEL) return false;
  out = {.steps = MIDIIN::CHANNELS, .most = Float(MIDIIN::CHANNELS)};
  for (Whole channel = 0; channel <= MIDIIN::CHANNELS; ++channel)
    out.labels.push_back(said(channel));
  return true;
}

const AUDIO::PLUGIN::Plug surface = {
  .create = create,
  .render = render,
  .meter = nullptr,
  .destroy = destroy,
  .parameters = parameters,
  .name = name,
  .reading = reading,
  .held = held,
  .control = control,
  .ins = {},
  .outs = {
    {AUDIO::PLUGIN::Port::NOTES, LABEL::NOTES},
    {AUDIO::PLUGIN::Port::CONTROL, LABEL::CONTROL},
    {AUDIO::PLUGIN::Port::PROGRAM, LABEL::PROGRAM}}};

[[maybe_unused]] const Flag offered = PLUGIN::offer(
  {.name = NAME, .type = TYPE, .surface = &surface, .bind = listen});

}  // namespace
