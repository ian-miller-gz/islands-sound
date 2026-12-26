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
    into.push_back(entry.edge);
    into.back().offset = std::min(entry.edge.offset, frames - 1);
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
  Whole frames) {
  const Whole from = ::list.size;
  AUDIO::PLUGIN::Event edge = ::event(message, kind);
  edge.offset = RENDER::placed(CONTROL::arrival(message), frames);
  for (Whole row = 0; row < table.size; ++row)
    ::placed(table.routes[row], message, edge);
  if (kind == ::Event::NOTE_OFF || ::list.size != from) followed(message, kind);
  if (::list.size == from) return;
  ::list.entries[from].leads = true;
  if (kind == AUDIO::PLUGIN::Event::NOTE_ON) ::direct.fetch_add(1);
}

void SOUND::RENDER::LIVE::settle(Whole frames) { settle(::list, frames); }

void SOUND::RENDER::LIVE::spend() { ::list.size = 0; }

void SOUND::RENDER::LIVE::give(
  Vector<AUDIO::PLUGIN::Event> &into, Whole node, Whole frames) {
  ::copied(into, node, NONE, frames);
}

void SOUND::RENDER::LIVE::give(
  Vector<AUDIO::PLUGIN::Event> &into, const String &root, Whole out,
  Whole frames) {
  ::copied(into, GRAPH::PLAN::at(root), out, frames);
}

void SOUND::RENDER::LIVE::count() { ++::handed; }

auto SOUND::RENDER::LIVE::read() -> Reading {
  const Reading now = {::direct.load(), ::handed};
  const Reading since = {
    now.direct - ::seen.direct, now.handed - ::seen.handed};
  ::seen = now;
  return since;
}
