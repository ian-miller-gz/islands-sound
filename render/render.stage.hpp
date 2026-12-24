// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "render.internal.hpp"

namespace SOUND::RENDER::STAGE {

void opened(const Pass &pass);

void closed(Whole frames);

void left(
  const GRAPH::Exit &exit, const Vector<Vector<AUDIO::PLUGIN::Sample>> &from,
  Vector<Vector<AUDIO::PLUGIN::Sample>> &into, Whole frames);

void played(Wave &wave, Whole node, Whole frames);

}  // namespace SOUND::RENDER::STAGE
