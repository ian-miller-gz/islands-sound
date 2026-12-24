// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.hpp"

namespace SOUND::GRAPH::INTAKE {

struct Face {
  Whole index = 0;
  Whole count = 0;
};

auto writing() -> Face;

void publish();

auto applied() -> Whole;

auto awaited(const Intake &held, Whole parameter) -> const Handed *;

}  // namespace SOUND::GRAPH::INTAKE
