// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../graph.hpp"
#include "../timeline.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Cause;
using DIAGNOSIS::Spot;

constexpr STRING::Hot PARTED = "why.cable.parted";
constexpr STRING::Hot ELSEWHERE = "why.channel";
constexpr STRING::Hot BARE = "why.instrument.none";
constexpr STRING::Hot LOST = "why.device.lost";

auto channelled(const Spot &lane, const Node &device, Whole sent) -> Cause {
  const Whole track = DIAGNOSIS::entered(device.claim);
  return {
    .key = ::ELSEWHERE,
    .said =
      {device.name, std::format("{}", device.channel + 1),
       DIAGNOSIS::named(track, lane.out), std::format("{}", sent + 1)},
    .repair = DIAGNOSIS::LISTEN,
    .place = DIAGNOSIS::DEVICE,
    .at = {.track = track, .lane = lane.out, .node = device.name},
    .channel = sent};
}

auto unheard(const Spot &lane, const Spot &end, const Node &device) -> Cause {
  const Node &root = DIAGNOSIS::held(lane.node),
             &from = DIAGNOSIS::held(end.node);
  const Whole sent = root.outs[lane.out].channel;
  if (
    lane == end && sent != NONE && device.channel != NONE &&
    device.channel != sent)
    return ::channelled(lane, device, sent);
  const Whole track = DIAGNOSIS::entered(root.name);
  const Whole out =
    lane == end ? lane.out : DIAGNOSIS::first(from.outs, KIND::NOTES);
  return DIAGNOSIS::joining(
    {.key = ::PARTED,
     .said =
       {lane == end ? DIAGNOSIS::named(track, lane.out) : from.name,
        device.name},
     .place = DIAGNOSIS::DEVICE,
     .at = {.track = track, .lane = lane.out, .node = device.name}},
    {from.name, out, device.name, DIAGNOSIS::first(device.ins, KIND::NOTES)});
}

auto lost(const String &root) -> const Node * {
  for (const Node &node : GRAPH::held().nodes)
    if (node.claim == root && GRAPH::missing(node.name)) return &node;
  return nullptr;
}

}  // namespace

auto SOUND::DIAGNOSIS::unplayed(const Vector<Spot> &came) -> Cause {
  const String &root = held(came[0].node).name;
  const Whole track = entered(root);
  if (const Node *gone = ::lost(root); gone != nullptr)
    return {
      .key = ::LOST,
      .said = {gone->name},
      .place = DEVICE,
      .at = {.track = track, .node = gone->name}};
  for (const String &device : GRAPH::takers(root, KIND::NOTES))
    if (const Node &node = held(GRAPH::at(device)); gives(node))
      return ::unheard(came[0], came.back(), node);
  return {
    .key = ::BARE,
    .said = {named(track)},
    .place = TRACK,
    .at = {.track = track}};
}
