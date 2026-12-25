// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../graph.hpp"

namespace SOUND::RENDER {

auto placed(Whole arrived, Whole frames) -> Whole;

auto placed(const GRAPH::Handed &entry, Flag tapped, Whole frames) -> Whole;

auto placed(const GRAPH::Intake &intake, Whole slot, Whole frames) -> Whole;

}  // namespace SOUND::RENDER
