// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "render.internal.hpp"

namespace SOUND::RENDER::GATHER {

void sum(
  const Vector<Vector<AUDIO::PLUGIN::Sample>> &from,
  Vector<Vector<AUDIO::PLUGIN::Sample>> &into, Whole frames);

void wired(Wave &wave, Whole node, const Node &sink, const Pass &pass);

void heard(Wave &wave, Whole node);

auto admitted(const Node &sink, const AUDIO::PLUGIN::Event &edge) -> Flag;

}  // namespace SOUND::RENDER::GATHER
