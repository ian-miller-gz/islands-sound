// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../control.hpp"
#include "../graph.hpp"
#include "../render.hpp"
#include "../stage.hpp"
#include "../timeline.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Cause;

constexpr STRING::Hot LOST = "why.device.lost";
constexpr STRING::Hot STARVED = "why.device.starved";
constexpr STRING::Hot BYPASSED = "why.device.bypassed";
constexpr STRING::Hot LOWERED = "why.volume.lowered";
constexpr STRING::Hot GOVERNED = "why.volume.governed";
constexpr Whole SAMPLES = 64;

auto owner(const Node &node) -> String {
  return node.seat == Node::ROOT ? node.name : node.claim;
}

auto leaving(const DIAGNOSIS::Spot &spot) -> Flag {
  const Node &node = DIAGNOSIS::held(spot.node);
  if (node.name == GRAPH::clock()) return true;
  const Vector<DIAGNOSIS::Spot> next = DIAGNOSIS::onward(spot);
  return !next.empty() &&
         std::ranges::all_of(next, [&](const DIAGNOSIS::Spot &one) {
           return ::owner(DIAGNOSIS::held(one.node)) != ::owner(node);
         });
}

auto stopped(const Node &node, STRING::Hot key, Whole repair) -> Cause {
  return {
    .key = key,
    .said = {DIAGNOSIS::named(node)},
    .repair = repair,
    .place = DIAGNOSIS::DEVICE,
    .at = {.track = DIAGNOSIS::entered(node.claim), .node = node.name}};
}

auto starved(const Node &node) -> Cause {
  const Whole in = GRAPH::starved(node.name);
  if (in == NONE || in >= node.ins.size()) return {};
  Cause cause = ::stopped(node, ::STARVED, DIAGNOSIS::NOTHING);
  cause.said.push_back(KIND::spoken(node.ins[in].kind));
  return cause;
}

auto sounding(const Address &address, Whole at) -> CONTROL::Sounded {
  const TIMELINE::Governed governed = RENDER::governed(address, at);
  return CONTROL::sounding(
    address, {.governed = governed.stated,
              .curve = governed.value,
              .memory = GRAPH::remembered(address.node, address.parameter)});
}

}  // namespace

auto SOUND::DIAGNOSIS::floored(const Node &node, const Span &span) -> Cause {
  const Address address = {.node = ::owner(node), .parameter = STAGE::VOLUME};
  const Whole track = entered(address.node);
  if (track == NONE || !GRAPH::rooted(address.node)) return {};
  const Whole step = std::max<Whole>(1, (span.to - span.from) / ::SAMPLES);
  Flag curved = false;
  Whole at = span.from;
  do {
    const CONTROL::Sounded sounded = ::sounding(address, at);
    if (sounded.value > STAGE::SILENT) return {};
    curved = curved || String(sounded.from) == CONTROL::CURVE;
  } while ((at += step) < span.to);
  return {
    .key = curved ? ::GOVERNED : ::LOWERED,
    .said = {named(track)},
    .repair = curved ? NOTHING : RAISE,
    .place = curved ? AUTOMATION : TRACK,
    .at = {.track = track, .node = address.node}};
}

auto SOUND::DIAGNOSIS::blocked(const Spot &spot, const Span &span) -> Cause {
  const Node &node = held(spot.node);
  if (node.seat == Node::ROOT) {
    if (const Whole track = entered(node.name); track != NONE)
      if (const Cause cause = hushed(track, NONE); *cause.key != '\0')
        return cause;
    if (node.quiet) return ::stopped(node, ::BYPASSED, ENGAGE);
  } else {
    if (GRAPH::missing(node.name)) return ::stopped(node, ::LOST, NOTHING);
    if (const Cause cause = ::starved(node); *cause.key != '\0') return cause;
    if (node.quiet && gives(node) && !takes(node))
      return ::stopped(node, ::BYPASSED, ENGAGE);
  }
  return ::leaving(spot) ? floored(node, span) : Cause{};
}
