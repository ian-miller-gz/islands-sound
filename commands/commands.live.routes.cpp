// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../control.hpp"
#include "../graph.hpp"
#include "../kind.hpp"
#include "../render.hpp"
#include "../commands.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;
using GRAPH::ROUTES::Route;
using GRAPH::ROUTES::Table;

auto port(const String &device) -> Whole {
  for (Whole port = 0; port < MIDI::GET::ports(); ++port)
    if (MIDI::GET::named(port) == device) return port;
  return NONE;
}

auto sustains(const String &device) -> Flag {
  return std::ranges::none_of(
    CONTROL::MAP::held(), [&](const Binding &binding) {
      return binding.number == CONTROL::PEDAL &&
             (binding.device.empty() || binding.device == device);
    });
}

void added(Table &table, const Route &route) {
  if (table.size < GRAPH::ROUTES::ROWS && route.stand != nullptr)
    table.routes[table.size++] = route;
}

auto lane(
  const Vector<GRAPH::Reach> &reaches, const String &root, Whole channel)
  -> Whole {
  for (Whole at = 0; at < reaches.size(); ++at)
    if (reaches[at].root == root && COMMANDS::chosen(reaches, at, channel))
      return reaches[at].lane;
  return NONE;
}

auto first(const Vector<GRAPH::Reach> &reaches, Whole at) -> Flag {
  for (Whole other = 0; other < at; ++other)
    if (reaches[other].root == reaches[at].root) return false;
  return true;
}

void rooted(Table &table, Route route, const Vector<GRAPH::Reach> &reaches) {
  for (Whole at = 0; at < reaches.size(); ++at) {
    if (!::first(reaches, at)) continue;
    route.stand = GRAPH::ROUTES::stand(reaches[at].root);
    for (Whole channel = 0; channel < std::size(route.outs); ++channel)
      route.outs[channel] = ::lane(reaches, reaches[at].root, channel);
    ::added(table, route);
  }
}

void routed(Table &table, const String &node) {
  const String device = GRAPH::device(node);
  Route route = {
    .port = ::port(device),
    .channel = COMMANDS::channel(node),
    .sustains = ::sustains(device)};
  if (route.port == NONE) return;
  std::ranges::fill(route.outs, NONE);
  for (const String &plug : GRAPH::sinks(node, KIND::NOTES)) {
    route.stand = GRAPH::ROUTES::stand(plug);
    ::added(table, route);
  }
  ::rooted(table, route, GRAPH::reaches(node, KIND::NOTES));
}

}  // namespace

void SOUND::COMMANDS::routes() {
  Table *table = GRAPH::ROUTES::spare();
  if (table == nullptr) return;
  for (const String &node : GRAPH::inputs()) ::routed(*table, node);
}

auto SOUND::COMMANDS::direct(const MIDI::Message &message) -> Flag {
  return RENDER::VOICE::standing() && !RENDER::VOICE::lent() &&
         message.port != MIDI::INPUT::NONE &&
         GRAPH::ROUTES::routed(message.port);
}
