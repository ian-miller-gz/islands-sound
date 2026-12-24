// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <sstream>

#include "../graph.hpp"
#include "../render.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.change.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LED = "led", UNTURNED = "unturned";

auto addressed(const Change &change) -> Address {
  Address address;
  std::istringstream said(change.at);
  said >> address.node >> address.parameter;
  return address;
}

auto touched(const Address &address) -> const Value * {
  for (const Value &value : CONTROL::held())
    if (CONTROL::same(value.address, address)) return &value;
  return nullptr;
}

auto marked(const String &stood) -> Flag {
  return stood.ends_with(::LED) || stood.ends_with(::UNTURNED);
}

void led(const Change &change, Float value, const String &beside) {
  const Address address = ::addressed(change);
  if (beside == ::UNTURNED) return CONTROL::unturn(address);
  CONTROL::turn(address, value);
  if (beside == ::LED)
    CONTROL::restore(address);
  else if (::marked(change.stood))
    COMMANDS::overrule(address.node, address.parameter);
}

auto instant() -> Whole {
  const TRANSPORT::Marker marker = TRANSPORT::marker();
  return marker.playing ? marker.position : TRANSPORT::mark();
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::dialled(const Change &change) -> String {
  const Address address = ::addressed(change);
  if (GRAPH::vetted(address.node, address.parameter)[0] != '\0') return {};
  const Float memory = GRAPH::remembered(address.node, address.parameter);
  const Value *stood = ::touched(address);
  if (stood == nullptr) return std::format("{} {}", memory, ::UNTURNED);
  const TIMELINE::Governed governed = RENDER::governed(address, ::instant());
  if (governed.stated && !stood->overridden)
    return std::format("{} {}", stood->value, ::LED);
  const CONTROL::Sounded sounded = CONTROL::sounding(
    address,
    {.governed = governed.stated, .curve = governed.value, .memory = memory});
  return std::format("{}", sounded.value);
}

auto SOUND::COMMANDS::CHANGE::dialled(const Change &change, const String &value)
  -> Flag {
  const Address address = ::addressed(change);
  Float turned = 0.0f;
  String beside;
  std::istringstream said(value);
  if (!(said >> turned)) return false;
  said >> beside;
  if (GRAPH::hand(address.node, address.parameter, turned)[0] != '\0')
    return false;
  ::led(change, turned, beside);
  return true;
}

auto SOUND::COMMANDS::dialled(const String &node, Whole parameter, Float value)
  -> Flag {
  if (played(node, parameter, value, CONTROL::Hand::GRIPS)) return true;
  return CHANGE::redialled(node, parameter, value);
}

auto SOUND::COMMANDS::CHANGE::redialled(
  const String &node, Whole parameter, Float value) -> Flag {
  return kept(
    {.word = HISTORY::WORD::DIAL,
     .at = std::format("{} {}", node, parameter),
     .now = std::format("{}", value)});
}
