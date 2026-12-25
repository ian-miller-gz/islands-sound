// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <threads/shared.hpp>

#include "graph.hpp"

namespace SOUND::GRAPH {

struct Stand;

struct Mark {
  THREADS::Shared<Whole> taken{0};
};

namespace INTAKE {

struct Face {
  Whole index = 0;
  Whole count = 0;
};

auto writing() -> Face;

void publish();

auto spent() -> Flag;

auto taken(const Intake &held) -> Whole;

void renewed(Stand &stand);

void shifted(Stand &stand, Whole out, Flag gone);

auto awaited(const Intake &held, Whole parameter) -> const Handed *;

}  // namespace INTAKE

}  // namespace SOUND::GRAPH
