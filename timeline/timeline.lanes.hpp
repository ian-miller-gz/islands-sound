// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../arrangement.hpp"

namespace SOUND::TIMELINE {

auto stamped(const ARRANGEMENT::Track &track, Whole kind) -> String;

auto channel(Whole track, Whole lane, Whole channel) -> Flag;

auto force(Whole track, Whole lane, const Force &force) -> Flag;

}  // namespace SOUND::TIMELINE
