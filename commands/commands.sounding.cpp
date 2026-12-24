// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../control.hpp"
#include "../graph.hpp"
#include "../inventory.hpp"
#include "../render.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../commands.hpp"

namespace {
using namespace SOUND;

auto instant() -> Whole {
  const TRANSPORT::Marker marker = TRANSPORT::marker();
  return marker.playing ? marker.position : TRANSPORT::mark();
}

void standing(SHELL::Session &session) {
  session.print(std::format("values {}", CONTROL::held().size()));
  for (const Value &value : CONTROL::held())
    session.print(std::format(
      "value node {} parameter {} {:.3f}", value.address.node,
      value.address.parameter, value.value));
}

}  // namespace

auto SOUND::COMMANDS::offered(const Address &address, Whole at)
  -> CONTROL::Offer {
  const TIMELINE::Governed governed = RENDER::governed(address, at);
  return {
    .governed = governed.stated,
    .curve = governed.value,
    .memory = GRAPH::remembered(address.node, address.parameter)};
}

auto SOUND::COMMANDS::sounded(const Address &address, Whole at)
  -> CONTROL::Sounded {
  return CONTROL::sounding(address, offered(address, at));
}

auto SOUND::COMMANDS::sounded(const Address &address) -> CONTROL::Sounded {
  return sounded(address, ::instant());
}

void SOUND::COMMANDS::sounding(SHELL::Session &session) {
  if (session.arguments.size() < 3) return ::standing(session);
  if (!numbered(session, 2)) return;
  const Address address = {
    .node = session.arguments[1], .parameter = counted(session.arguments[2])};
  const CONTROL::Sounded sounded = COMMANDS::sounded(address);
  session.print(std::format(
    "sounding node {} parameter {} at {} value {:.3f} from {}", address.node,
    address.parameter, ::instant(), sounded.value, sounded.from));
}

void SOUND::COMMANDS::overrule(const String &node, Whole parameter) {
  const Address address = {.node = node, .parameter = parameter};
  if (RENDER::governed(address, ::instant()).stated) CONTROL::overrule(address);
}
