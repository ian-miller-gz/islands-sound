// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "control.internal.hpp"
#include "control.override.hpp"

namespace {
using namespace SOUND;

Vector<Value> tier;

auto stood(const Address &address) -> Value * {
  const auto found = std::ranges::find_if(::tier, [&](const Value &value) {
    return CONTROL::same(value.address, address);
  });
  return found == ::tier.end() ? nullptr : &*found;
}

}  // namespace

void SOUND::CONTROL::SCRIPT::hold(const Address &address, Float value) {
  Value *stood = ::stood(address);
  if (stood != nullptr) {
    stood->value = value;
    return;
  }
  ::tier.push_back({.address = address, .value = value});
  shift(address.node);
}

auto SOUND::CONTROL::SCRIPT::holding(const Address &address) -> Flag {
  return ::stood(address) != nullptr;
}

auto SOUND::CONTROL::SCRIPT::held(const Address &address) -> Float {
  const Value *stood = ::stood(address);
  return stood == nullptr ? 0.0f : stood->value;
}

auto SOUND::CONTROL::SCRIPT::holds() -> Vector<Address> {
  Vector<Address> addresses;
  for (const Value &value : ::tier) addresses.push_back(value.address);
  return addresses;
}

void SOUND::CONTROL::SCRIPT::release(const Address &address) {
  if (std::erase_if(::tier, [&](const Value &value) {
        return same(value.address, address);
      }) != 0)
    shift(address.node);
}

auto SOUND::CONTROL::SCRIPT::release() -> Vector<Address> {
  const Vector<Address> addresses = holds();
  for (const Address &address : addresses) shift(address.node);
  ::tier.clear();
  return addresses;
}

auto SOUND::CONTROL::superseded(const Address &address) -> Flag {
  return overridden(address) || SCRIPT::holding(address);
}
