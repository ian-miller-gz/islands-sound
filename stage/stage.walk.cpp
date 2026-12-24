// SPDX-License-Identifier: AGPL-3.0-or-later
#include "stage.internal.hpp"

namespace {
using namespace SOUND;
using STAGE::Level;
using STAGE::Ramp;
using Event = AUDIO::PLUGIN::Event;

auto wanted(const Level &level, Whole channel) -> Float {
  return STAGE::gained(level.held[STAGE::VOLUME].load()) *
         STAGE::panned(level.held[STAGE::PAN].load(), channel);
}

void aimed(Level &level, Flag snap) {
  for (Whole channel = 0; channel < STAGE::SIDES; ++channel) {
    Ramp &ramp = level.ramps[channel];
    ramp.goal = ::wanted(level, channel);
    ramp.left = snap ? 0 : STAGE::GLIDE;
    ramp.step = (ramp.goal - ramp.at) / Float(STAGE::GLIDE);
    if (snap || ramp.at == ramp.goal) ramp = {ramp.goal, ramp.goal};
  }
}

auto moves(const Event &event) -> Flag {
  return event.kind == Event::CONTROLLER && event.index < STAGE::PARAMETERS;
}

void taken(Level &level, const Event &event) {
  level.held[event.index].store(STAGE::clamped(event.index, event.value));
  ::aimed(level, level.fresh && event.offset == 0);
}

auto stepped(Ramp &ramp) -> Float {
  if (ramp.left == 0) return ramp.at;
  --ramp.left;
  ramp.at = ramp.left == 0 ? ramp.goal : ramp.at + ramp.step;
  return ramp.at;
}

auto still(const Level &level, const Vector<Event> &events) -> Flag {
  for (const Event &event : events)
    if (::moves(event)) return false;
  for (const Ramp &ramp : level.ramps)
    if (ramp.left != 0 || ramp.at != STAGE::FULL) return false;
  return true;
}

}  // namespace

auto SOUND::STAGE::walked(
  void *instance, const Vector<AUDIO::PLUGIN::Event> &events,
  Vector<Vector<Float>> &gains, Whole frames) -> Flag {
  if (instance == nullptr) return false;
  Level &level = *static_cast<Level *>(instance);
  if (::still(level, events)) return level.fresh = false, false;
  for (Vector<Float> &lane : gains) lane.resize(frames);
  Whole next = 0;
  for (Whole frame = 0; frame < frames; ++frame) {
    for (; next < events.size() && events[next].offset <= frame; ++next)
      if (::moves(events[next])) ::taken(level, events[next]);
    for (Whole channel = 0; channel < gains.size(); ++channel)
      gains[channel][frame] =
        channel < SIDES ? ::stepped(level.ramps[channel]) : FULL;
  }
  level.fresh = false;
  return true;
}
