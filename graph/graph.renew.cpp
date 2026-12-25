// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.intake.hpp"
#include "graph.internal.hpp"

auto SOUND::GRAPH::renew(Whole at) -> Stand & {
  Stand &stood = stand(at);
  Stand &fresh = slot(stood);
  INTAKE::renewed(fresh);
  stood.lent = held().nodes[at].seat == Node::ROOT;
  retire(stood);
  stands()[at] = &fresh;
  PLAN::owe();
  return fresh;
}
