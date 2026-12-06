// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../plugin.hpp"
#include "control.internal.hpp"

namespace {
using namespace SOUND;
using CONTROL::MAP::Binding;

Vector<Binding> bindings;

void unbind(const Address &address) {
  std::erase_if(::bindings, [&](const Binding &binding) {
    return CONTROL::same(binding.address, address);
  });
}

}  // namespace

void SOUND::CONTROL::MAP::disarm(const Address &address) {
  ::unbind(address);
  if (CONTROL::same(listening(), address)) cancel();
}

auto SOUND::CONTROL::MAP::bound(const Address &address) -> Binding {
  for (const Binding &binding : ::bindings)
    if (CONTROL::same(binding.address, address)) return binding;
  return {.address = address};
}

auto SOUND::CONTROL::MAP::held() -> const Vector<Binding> & {
  return ::bindings;
}

auto SOUND::CONTROL::MAP::learned() -> Vector<Binding> & { return ::bindings; }

void SOUND::CONTROL::MAP::adopt(const Vector<Binding> &bindings) {
  ::bindings = bindings;
  drained();
  forget();
  cancel();
}

auto SOUND::CONTROL::MAP::settle(const Vector<String> &gone)
  -> Vector<Binding> {
  forget();
  Vector<Binding> dropped;
  for (const String &node : gone) {
    for (const Binding &binding : ::bindings)
      if (binding.address.node == node) dropped.push_back(binding);
    std::erase_if(::bindings, [&](const Binding &binding) {
      return binding.address.node == node;
    });
    if (listening().node == node) cancel();
  }
  return dropped;
}

void SOUND::CONTROL::MAP::give(const Vector<Binding> &bindings) {
  for (const Binding &binding : bindings) {
    ::unbind(binding.address);
    ::bindings.push_back(binding);
  }
}

auto SOUND::CONTROL::MAP::scaled(
  const AUDIO::PLUGIN::Control &control, Float fraction) -> Float {
  return PLUGIN::scaled(control, fraction * PLUGIN::FULL);
}
