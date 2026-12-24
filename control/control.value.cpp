// SPDX-License-Identifier: AGPL-3.0-or-later
#include "control.internal.hpp"
#include "control.map.hpp"

namespace {
using namespace SOUND;

Vector<Value> standing;
Vector<Value> rests;

}  // namespace

auto SOUND::CONTROL::values() -> Vector<Value> & { return ::standing; }

auto SOUND::CONTROL::rests() -> Vector<Value> & { return ::rests; }

auto SOUND::CONTROL::held() -> const Vector<Value> & { return ::standing; }

void SOUND::CONTROL::adopt(const Vector<Value> &values) {
  Live &live = CONTROL::standing();
  ::standing = values;
  live.routed.clear();
  live.touches.clear();
  if (live.lane != NONE) drive(NONE);
  arm(false);
  SCRIPT::release();
  MAP::adopt({});
}

auto SOUND::CONTROL::same(const Address &one, const Address &two) -> Flag {
  return one.parameter == two.parameter && one.node == two.node;
}

auto SOUND::CONTROL::found(Vector<Value> &rows, const Address &address)
  -> Value * {
  for (Value &row : rows)
    if (same(row.address, address)) return &row;
  return nullptr;
}

auto SOUND::CONTROL::resting(const Address &address, Float memory) -> Float {
  for (Vector<Value> *rows : {&::standing, &::rests})
    if (const Value *held = found(*rows, address)) return held->value;
  ::rests.push_back({.address = address, .value = memory});
  return memory;
}

auto SOUND::CONTROL::sounding(const Address &address, const Offer &offer)
  -> Sounded {
  if (offer.arced) return {.from = ARC, .value = offer.arc};
  if (SCRIPT::holding(address))
    return {.from = SCRIPT::TIER, .value = SCRIPT::held(address)};
  return SCRIPT::under(address, offer);
}

auto SOUND::CONTROL::SCRIPT::under(const Address &address, const Offer &offer)
  -> Sounded {
  const Value *stood = found(::standing, address);
  if (stood != nullptr && stood->overridden)
    return {.from = VALUE, .value = stood->value};
  if (offer.governed) return {.from = CURVE, .value = offer.curve};
  if (stood != nullptr) return {.from = VALUE, .value = stood->value};
  return {.from = MEMORY, .value = offer.memory};
}
