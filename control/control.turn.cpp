// SPDX-License-Identifier: AGPL-3.0-or-later
#include "control.internal.hpp"

void SOUND::CONTROL::turn(const Address &address, Float value) {
  for (Value &touched : values())
    if (same(touched.address, address)) {
      touched.value = value;
      return;
    }
  values().push_back({.address = address, .value = value});
}

void SOUND::CONTROL::unturn(const Address &address) {
  std::erase_if(values(), [&](const Value &touched) {
    return same(touched.address, address);
  });
}
