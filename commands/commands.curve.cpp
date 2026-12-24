// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../control.hpp"
#include "../graph.hpp"
#include "../inventory.hpp"
#include "../transport.hpp"
#include "commands.change.hpp"
#include "commands.dial.hpp"

namespace {
using namespace SOUND;

auto measured(const String &token) -> Float {
  return std::strtof(token.c_str(), nullptr);
}

auto refused(Whole stock) -> STRING::Hot {
  const Inventory &pool = INVENTORY::held();
  if (stock >= pool.stocks.size()) return "no such stock";
  const Whole kind = pool.stocks[stock].kind;
  return kind == KIND::LOGIC ? KIND::GET::rest(kind) : "stock carries no curve";
}

void pinned(const Address &address) {
  if (TRANSPORT::acting())
    CONTROL::resting(
      address, GRAPH::remembered(address.node, address.parameter));
}

auto turned(const Address &address, Float value) -> STRING::Hot {
  const STRING::Hot why = GRAPH::vetted(address.node, address.parameter);
  if (why[0] != '\0') return why;
  if (!TRANSPORT::acting()) {
    COMMANDS::CHANGE::redialled(address.node, address.parameter, value);
    return "";
  }
  const STRING::Hot refused =
    GRAPH::hand(address.node, address.parameter, value);
  if (refused[0] == '\0') CONTROL::SCRIPT::hold(address, value);
  return refused;
}

}  // namespace

void SOUND::COMMANDS::aim(SHELL::Session &session) {
  if (session.arguments.size() < 4)
    return session.print("aim <stock> <node> <parameter>");
  if (!numbered(session, 3)) return;
  const Whole stock = counted(session.arguments[1]);
  const STRING::Hot why = ::refused(stock);
  if (why[0] != '\0') return session.print(std::format("aim refused: {}", why));
  const Address address = {
    .node = session.arguments[2], .parameter = counted(session.arguments[3])};
  INVENTORY::aim(stock, address);
  session.print(
    std::format(
      "aimed stock {} at node {} parameter {}", stock, address.node,
      address.parameter));
}

void SOUND::COMMANDS::plot(SHELL::Session &session) {
  if (session.arguments.size() < 4)
    return session.print("plot <stock> <at> <value>");
  if (!numbered(session, 2)) return;
  const Whole stock = counted(session.arguments[1]);
  const STRING::Hot why = ::refused(stock);
  if (why[0] != '\0')
    return session.print(std::format("plot refused: {}", why));
  const Point point = {
    .at = counted(session.arguments[2]),
    .value = ::measured(session.arguments[3])};
  HISTORY::take(stock, INVENTORY::held().stocks[stock]);
  INVENTORY::plot(stock, point);
  HISTORY::wrote("plot", stock, INVENTORY::held().stocks[stock]);
  session.print(
    std::format(
      "plotted stock {} at {} value {:.3f} points {}", stock, point.at,
      point.value, INVENTORY::held().stocks[stock].curve.points.size()));
}

void SOUND::COMMANDS::dial(SHELL::Session &session) {
  if (session.arguments.size() < 4)
    return session.print("dial <node> <parameter> <value>");
  const Whole parameter = DIAL::parameter(session.arguments);
  if (parameter == NONE)
    return session.print(std::format("dial refused: {}", DIAL::ABSENT));
  const Address address = {
    .node = session.arguments[1], .parameter = parameter};
  const Float value = ::measured(session.arguments.back());
  tend();
  ::pinned(address);
  if (!played(address.node, parameter, value, CONTROL::Hand::STAYS)) {
    const STRING::Hot why = ::turned(address, value);
    if (why[0] != '\0')
      return session.print(std::format("dial refused: {}", why));
  }
  session.print(
    std::format(
      "dialled node {} parameter {} to {:.3f} run {}", address.node,
      address.parameter, value, GRAPH::handed(address.node).size));
}
