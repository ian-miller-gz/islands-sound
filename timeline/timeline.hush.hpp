// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../arrangement.hpp"

namespace SOUND::TIMELINE {

auto mute(Whole track, Whole lane, Flag on) -> Flag;

auto muted(Whole track, Whole lane) -> Flag;

auto solo(Whole track, Whole lane, Flag on) -> Flag;

auto soloed(Whole track, Whole lane) -> Flag;

auto reorder(Whole from, Whole to) -> Flag;

}  // namespace SOUND::TIMELINE
