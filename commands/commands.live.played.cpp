// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../graph.hpp"
#include "../commands.hpp"
#include "commands.live.hpp"

namespace {
using namespace SOUND;
using CONTROL::Hand;

auto stepped(const Address &address) -> Flag {
  return GRAPH::INSTANCE::described(address.node, address.parameter).steps != 0;
}

}  // namespace

auto SOUND::COMMANDS::played(
  const String &node, Whole parameter, Float value, Hand hand) -> Flag {
  if (!LIVE::taking(node) || GRAPH::vetted(node, parameter)[0] != '\0')
    return false;
  const Address address = {.node = node, .parameter = parameter};
  const Float before = sounded(address).value;
  if (GRAPH::hand(node, parameter, value)[0] != '\0') return false;
  CONTROL::touch(
    address, value, before, ::stepped(address) ? Hand::STAYS : hand);
  return true;
}

void SOUND::COMMANDS::LIVE::loosed() {
  for (const CONTROL::Loosed &one : CONTROL::loosed())
    GRAPH::hand(one.address.node, one.address.parameter, one.value);
}
