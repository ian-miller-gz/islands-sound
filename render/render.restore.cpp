// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../control.hpp"
#include "render.internal.hpp"
#include "render.rest.hpp"

namespace {
using namespace SOUND;

Whole seen = NONE;
Vector<Address> automated;

void given(const Address &address, Float value) {
  GRAPH::restore(address.node, address.parameter, value);
}

auto listed(const Vector<Address> &held, const Address &address) -> Flag {
  return std::ranges::any_of(
    held, [&](const Address &one) { return CONTROL::same(one, address); });
}

}  // namespace

void SOUND::RENDER::restore(Whole at) {
  GRAPH::discard();
  for (const Value &stood : CONTROL::held())
    ::given(stood.address, stood.value);
  for (const Address &address : CONTROL::SCRIPT::holds())
    ::given(address, CONTROL::SCRIPT::held(address));
  for (const Address &address : REST::addressed(REST::spanned())) {
    if (CONTROL::superseded(address)) continue;
    const TIMELINE::Governed governed = RENDER::governed(address, at);
    ::given(address, governed.stated ? governed.value : REST::resting(address));
  }
}

void SOUND::RENDER::released() {
  if (moved() == ::seen) return;
  ::seen = moved();
  const Vector<Address> now = REST::addressed(REST::spanned());
  const Vector<Address> before = std::exchange(::automated, now);
  for (const Address &address : before)
    if (
      !::listed(now, address) && !CONTROL::superseded(address) &&
      GRAPH::at(address.node) != NONE)
      GRAPH::hand(address.node, address.parameter, REST::resting(address));
}
