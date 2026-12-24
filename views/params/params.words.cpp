// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../commands.hpp"
#include "../../control.hpp"
#include "../../graph.hpp"
#include "params.internal.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;

constexpr Whole SAID = 3;
constexpr Whole CHANNELED = 4;
constexpr Whole DEVICED = 5;
constexpr Whole FIRST = 0;

auto row(const SHELL::Session &session) -> Address {
  return {
    .node = session.arguments[1],
    .parameter = COMMANDS::counted(session.arguments[2])};
}

void arm(SHELL::Session &session) {
  if (session.arguments.size() < ::SAID)
    return session.print("arm <node> <parameter>");
  const Address address = ::row(session);
  const STRING::Hot why = GRAPH::vetted(address.node, address.parameter);
  if (why[0] != '\0') return session.print(std::format("arm refused: {}", why));
  CONTROL::MAP::arm(address);
  session.print(std::format(
    "listening node {} parameter {}", address.node, address.parameter));
}

void disarm(SHELL::Session &session) {
  if (session.arguments.size() < ::SAID)
    return session.print("disarm <node> <parameter>");
  const Address address = ::row(session);
  if (
    !VIEWS::RACK::listening(address) &&
    CONTROL::MAP::bound(address).number == NONE)
    return session.print("disarm refused: unbound");
  CONTROL::MAP::disarm(address);
  session.print(std::format(
    "disarmed node {} parameter {}", address.node, address.parameter));
}

void twist(SHELL::Session &session) {
  if (session.arguments.size() < ::SAID)
    return session.print("twist <number> <value> [channel] [device]");
  if (!COMMANDS::numbered(session, 1, 3)) return;
  const Whole number =
    std::min(COMMANDS::counted(session.arguments[1]), CONTROL::LOUDEST);
  const Whole value =
    std::min(COMMANDS::counted(session.arguments[2]), CONTROL::LOUDEST);
  const Whole channel = session.arguments.size() < ::CHANNELED
                          ? ::FIRST
                          : COMMANDS::counted(session.arguments[3]);
  CONTROL::read(
    MIDI::Message{
      .kind = MIDI::Message::CONTROL,
      .channel = channel,
      .first = number,
      .second = value},
    session.arguments.size() < ::DEVICED ? String() : session.arguments[4]);
  session.print(std::format("twisted {} {}", number, value));
}

}  // namespace

auto SOUND::VIEWS::RACK::words() -> Vector<SHELL::Command> {
  return {
    {"arm", "", ::arm},
    {"disarm", "", ::disarm},
    {"twist", "", ::twist},
    {"panels", "", panels},
    {"abreast", "", abreast}};
}
