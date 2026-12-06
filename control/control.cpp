// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "control.internal.hpp"
#include "control.map.hpp"

namespace {
using namespace SOUND;

CONTROL::Live live;

}  // namespace

auto SOUND::CONTROL::standing() -> Live & { return ::live; }

void SOUND::CONTROL::drive(Whole track) { drive(track, NONE); }

void SOUND::CONTROL::drive(Whole track, Whole lane) {
  if (::live.track != track) lift();
  ::live.track = track;
  ::live.lane = lane;
}

auto SOUND::CONTROL::driven() -> Whole { return ::live.track; }

auto SOUND::CONTROL::laned() -> Whole { return ::live.lane; }

void SOUND::CONTROL::aim(const String &node) { ::live.aim = node; }

auto SOUND::CONTROL::aimed() -> String { return ::live.aim; }

auto SOUND::CONTROL::settle(const Vector<String> &gone) -> Holdings {
  const auto left = [&gone](const Value &held) {
    return std::ranges::find(gone, held.address.node) != gone.end();
  };
  for (const String &name : gone)
    if (::live.aim == name) ::live.aim.clear();
  for (const Address &address : SCRIPT::holds())
    if (std::ranges::find(gone, address.node) != gone.end())
      SCRIPT::release(address);
  Holdings kept = {.bindings = MAP::settle(gone)};
  std::ranges::copy_if(values(), std::back_inserter(kept.values), left);
  std::erase_if(values(), left);
  std::erase_if(rests(), left);
  lift();
  return kept;
}

void SOUND::CONTROL::give(const Holdings &kept) {
  for (const Value &value : kept.values) {
    std::erase_if(values(), [&value](const Value &held) {
      return same(held.address, value.address);
    });
    values().push_back(value);
  }
  MAP::give(kept.bindings);
}

auto SOUND::CONTROL::arrived() -> const Vector<AUDIO::PLUGIN::Event> & {
  return ::live.arrived;
}

void SOUND::CONTROL::taken() {
  ::live.arrived.clear();
  ::live.heard.clear();
}

auto SOUND::CONTROL::heard() -> const Vector<Heard> & { return ::live.heard; }

void SOUND::CONTROL::route(const String &node) { ++::live.routed[node]; }

auto SOUND::CONTROL::routed(const String &node) -> Whole {
  const auto found = ::live.routed.find(node);
  return found == ::live.routed.end() ? 0 : found->second;
}

void SOUND::CONTROL::close() {
  lift();
  listening(false);
  ::live = {};
  values().clear();
  rests().clear();
  MAP::adopt({});
}
