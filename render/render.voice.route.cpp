// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/audio.hpp>

#include "../graph.hpp"
#include "render.voice.hpp"
#include "render.voice.internal.hpp"

auto SOUND::RENDER::VOICE::named(const Node &node) -> const String & {
  return node.device.empty() ? wanted : node.device;
}

auto SOUND::RENDER::VOICE::routed(const Node &node) -> AUDIO::OUTPUT::Device {
  const Vector<AUDIO::OUTPUT::Device> rows = AUDIO::OUTPUT::GET::devices();
  for (const String &name : {node.device, wanted}) {
    const auto row =
      std::ranges::find(rows, name, &AUDIO::OUTPUT::Device::name);
    if (!name.empty() && row != rows.end()) return *row;
  }
  return {};
}

auto SOUND::RENDER::VOICE::paired(const Node &node) -> Whole {
  const Flag own = node.device.empty() || node.device == route.taken;
  return own && node.lane < width ? node.lane : 0;
}

auto SOUND::RENDER::VOICE::routes() -> Route {
  return standing() ? route : Route{};
}
