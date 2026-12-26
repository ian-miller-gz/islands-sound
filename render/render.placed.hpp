// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../graph.hpp"

namespace SOUND::RENDER {

auto placed(Whole arrived, Whole frames) -> Whole;

auto noted(const AUDIO::PLUGIN::Event &edge, Whole offset) -> Whole;

auto placed(const GRAPH::Intake &intake, Whole slot, Whole frames) -> Whole;

}  // namespace SOUND::RENDER
