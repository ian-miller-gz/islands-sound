// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../graph.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "views.why.hpp"

using namespace SOUND;

auto SOUND::VIEWS::WHY::offered(Whole track, Whole lane) -> Flag {
  const Whole kind = TIMELINE::held().tracks[track].lanes[lane].kind;
  return kind == KIND::AUDIO || kind == KIND::NOTES;
}

auto SOUND::VIEWS::WHY::played(const String &node) -> Flag {
  const Whole at = GRAPH::at(node);
  if (at == NONE) return false;
  return node == GRAPH::clock() ||
         std::ranges::contains(
           GRAPH::held().nodes[at].outs, KIND::AUDIO, &Port::kind);
}
