// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "control.internal.hpp"
#include "control.map.pickup.hpp"

namespace {
using namespace SOUND;

Vector<Value> reports;

auto found(const Address &address) -> const Value * {
  for (const Value &report : ::reports)
    if (CONTROL::same(report.address, address)) return &report;
  return nullptr;
}

void drop(const Address &address) {
  std::erase_if(::reports, [&](const Value &report) {
    return CONTROL::same(report.address, address);
  });
}

}  // namespace

void SOUND::CONTROL::MAP::forget() { ::reports.clear(); }

void SOUND::CONTROL::MAP::pick(const Address &address, Flag on) {
  for (Binding &binding : learned())
    if (CONTROL::same(binding.address, address)) binding.pickup = on;
  ::drop(address);
}

auto SOUND::CONTROL::MAP::caught(
  const Address &address, Float turned, Float present, Float step) -> Flag {
  const Value *last = ::found(address);
  const Flag crossed =
    last != nullptr && (last->value - present) * (turned - present) <= 0.0f;
  ::drop(address);
  ::reports.push_back({.address = address, .value = turned});
  return !bound(address).pickup || std::abs(turned - present) <= step ||
         crossed;
}

auto SOUND::CONTROL::MAP::waiting(
  const Address &address, Float present, Float step) -> Flag {
  if (!bound(address).pickup) return false;
  const Value *last = ::found(address);
  return last == nullptr || std::abs(last->value - present) > step;
}
