// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <threads.hpp>

#include "../control.hpp"
#include "render.internal.hpp"
#include "render.live.hpp"
#include "render.placed.hpp"

namespace {
using namespace SOUND;
using GRAPH::ROUTES::Route;
using Event = AUDIO::PLUGIN::Event;

RENDER::LIVE::List list;
THREADS::Shared<Whole> direct{0};
Whole handed = 0;
RENDER::LIVE::Reading seen;

auto placed(const Route &route, const MIDI::Message &message, const Event &edge)
  -> Flag {
  if (!RENDER::LIVE::admitted(route, message) || route.stand == nullptr)
    return false;
  if (::list.size == RENDER::LIVE::ENTRIES) return false;
  ::list.entries[::list.size++] = {
    route.stand, route.outs[message.channel], edge};
  return true;
}

void copied(Vector<Event> &into, Whole node, Whole out, Whole frames) {
  const Vector<GRAPH::Stand *> &stands = GRAPH::played().stands;
  if (node >= stands.size() || frames == 0) return;
  for (Whole at = 0; at < ::list.size; ++at) {
    const RENDER::LIVE::Entry &entry = ::list.entries[at];
    if (entry.stand != stands[node] || entry.out != out) continue;
    into.push_back(entry.event);
    into.back().offset = std::min(entry.event.offset, frames - 1);
  }
}

auto event(const MIDI::Message &message, Whole kind) -> Event {
  const Float force = Float(message.second) / Float(CONTROL::LOUDEST);
  return {
    kind, 0, message.first, kind == Event::NOTE_ON ? force : 0.0f,
    message.channel};
}

}  // namespace

auto SOUND::RENDER::LIVE::admitted(
  const Route &route, const MIDI::Message &message) -> Flag {
  return route.port == message.port &&
         (route.channel == 0 || route.channel == message.channel + 1);
}

void SOUND::RENDER::LIVE::route(
  const GRAPH::ROUTES::Table &table, const MIDI::Message &message, Whole kind,
  Whole frames, Flag tapped) {
  const Whole from = ::list.size;
  const AUDIO::PLUGIN::Event edge = ::event(message, kind);
  for (Whole row = 0; row < table.size; ++row)
    ::placed(table.routes[row], message, edge);
  if (::list.size == from) return;
  const Whole offset = RENDER::placed(
    {.edge = edge, .arrived = CONTROL::arrival(message)}, tapped, frames);
  for (Whole at = from; at < ::list.size; ++at)
    ::list.entries[at].event.offset = offset;
  if (kind == AUDIO::PLUGIN::Event::NOTE_ON) ::direct.fetch_add(1);
}

void SOUND::RENDER::LIVE::spend() { ::list.size = 0; }

void SOUND::RENDER::LIVE::give(
  Vector<AUDIO::PLUGIN::Event> &into, Whole node, Whole frames) {
  ::copied(into, node, NONE, frames);
}

void SOUND::RENDER::LIVE::give(
  Vector<AUDIO::PLUGIN::Event> &into, const String &root, Whole out,
  Whole frames) {
  const Whole from = into.size();
  ::copied(into, GRAPH::PLAN::at(root), out, frames);
  for (Whole at = from; at < into.size(); ++at)
    if (into[at].kind == AUDIO::PLUGIN::Event::NOTE_OFF)
      STRUCK::lifted(root, out, into[at].index);
}

void SOUND::RENDER::LIVE::count() { ++::handed; }

auto SOUND::RENDER::LIVE::read() -> Reading {
  const Reading now = {::direct.load(), ::handed};
  const Reading since = {
    now.direct - ::seen.direct, now.handed - ::seen.handed};
  ::seen = now;
  return since;
}
