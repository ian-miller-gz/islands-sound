// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../graph.hpp"
#include "../../history.hpp"
#include "levels.internal.hpp"

namespace {
using namespace SOUND;

Flag arcing = false;
Flag stirred = false;

}  // namespace

void SOUND::VIEWS::LEVELS::settle() {
  if (::arcing && !::stirred && !VIEWS::gripped()) {
    HISTORY::end();
    ::arcing = false;
  }
  ::stirred = false;
}

void SOUND::VIEWS::LEVELS::turn(const Address &address, Float value) {
  if (!::arcing) HISTORY::begin();
  ::arcing = true;
  ::stirred = true;
  CONTROL::SCRIPT::release(address);
  COMMANDS::dialled(address.node, address.parameter, value);
  COMMANDS::overrule(address.node, address.parameter);
}

void SOUND::VIEWS::LEVELS::put(const Address &address, Float value) {
  CONTROL::SCRIPT::release(address);
  using CONTROL::Hand;
  if (COMMANDS::played(address.node, address.parameter, value, Hand::STAYS))
    return;
  turn(address, value);
}

void SOUND::VIEWS::LEVELS::frame() {
  settle();
  hear();
}

auto SOUND::VIEWS::LEVELS::address(const String &root, Whole parameter)
  -> Address {
  return {.node = root, .parameter = parameter};
}

auto SOUND::VIEWS::LEVELS::described(const Address &address)
  -> AUDIO::PLUGIN::Control {
  return GRAPH::INSTANCE::described(address.node, address.parameter);
}

auto SOUND::VIEWS::LEVELS::value(const Address &address) -> Float {
  return COMMANDS::sounded(address, VIEWS::instant()).value;
}
