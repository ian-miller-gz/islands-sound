// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "control.internal.hpp"
#include "control.override.hpp"

namespace {
using namespace SOUND;
using CONTROL::Entry;
using CONTROL::Hand;
using CONTROL::Live;
using CONTROL::Touch;

constexpr Whole REST = CONTROL::SECOND / 2;

auto stood(const Address &address) -> Vector<Value> {
  Vector<Value> prior;
  for (const Value &value : CONTROL::values())
    if (CONTROL::same(value.address, address)) prior.push_back(value);
  return prior;
}

auto touched(Live &live, const Address &address, Float before) -> Touch & {
  for (Touch &one : live.touches)
    if (CONTROL::same(one.address, address)) return one;
  live.touches.push_back(
    {.address = address, .prior = ::stood(address), .before = before});
  return live.touches.back();
}

void restored(Live &live, const Touch &touch) {
  std::erase_if(CONTROL::values(), [&](const Value &value) {
    return CONTROL::same(value.address, touch.address);
  });
  for (const Value &value : touch.prior) CONTROL::values().push_back(value);
  CONTROL::shift(touch.address.node);
  live.loosed.push_back({touch.address, touch.before});
}

void ended(Live &live, const Touch &touch) {
  CONTROL::note(
    {.kind = Entry::LEFT,
     .number = touch.address.parameter,
     .at = CONTROL::reached(live, CONTROL::instant()),
     .value = touch.before,
     .node = touch.address.node});
  ::restored(live, touch);
}

auto over(const Live &live, const Touch &touch, Whole now) -> Flag {
  if (touch.hand == Hand::GRIPS) return !live.gripped;
  return touch.hand == Hand::RESTS && now > touch.stamp + ::REST;
}

}  // namespace

void SOUND::CONTROL::touch(
  const Address &address, Float value, Float before, Hand hand) {
  Live &live = standing();
  Touch &held = ::touched(live, address, before);
  held.stamp = instant();
  const Flag loose =
    hand == Hand::GRIPS && !live.gripped && held.hand != Hand::GRIPS;
  held.hand = loose ? Hand::RESTS : hand;
  turn(address, value);
  overrule(address);
  note(
    {.kind = Entry::TURNED,
     .number = address.parameter,
     .at = reached(live, held.stamp),
     .value = value,
     .node = address.node});
}

void SOUND::CONTROL::grip(Flag held) { standing().gripped = held; }

void SOUND::CONTROL::rested() {
  Live &live = standing();
  const Whole now = instant();
  Vector<Touch> left;
  for (const Touch &touch : live.touches)
    if (::over(live, touch, now))
      ::ended(live, touch);
    else
      left.push_back(touch);
  live.touches = left;
}

void SOUND::CONTROL::lifted() {
  Live &live = standing();
  for (const Touch &touch : live.touches) ::ended(live, touch);
  live.touches.clear();
}

auto SOUND::CONTROL::loosed() -> Vector<Loosed> {
  return std::exchange(standing().loosed, {});
}
