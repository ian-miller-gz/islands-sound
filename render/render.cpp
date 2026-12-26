// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.cuts.hpp"
#include "render.internal.hpp"
#include "render.plugged.hpp"
#include "render.stage.hpp"

namespace {
using namespace SOUND;

Whole handed = 0;
Flag behind = false;

auto opened(const RENDER::Walk &walk, Flag jumped, Flag swapped, Whole plan)
  -> Flag {
  const Flag caught = swapped && ::behind && walk.start != NONE;
  if (swapped) ::behind = false;
  if (jumped && !swapped) ::behind = GRAPH::awaits(plan);
  return jumped || caught;
}

auto passed(const RENDER::Walk &walk, Whole frames, Whole plan)
  -> RENDER::Pass {
  const Flag jumped = RENDER::STRUCK::jumped(walk, frames);
  const Flag swapped = GRAPH::adopt(plan);
  RENDER::Pass pass = {
    .walk = walk,
    .frames = frames,
    .jumped = ::opened(walk, jumped, swapped, plan),
    .swapped = swapped};
  pass.stated = RENDER::stated(pass);
  pass.risen = RENDER::WRAP::opened(walk, frames, pass.jumped);
  return pass;
}

}  // namespace

auto SOUND::RENDER::delivery() -> Whole & { return ::handed; }
auto SOUND::RENDER::delivered() -> Whole { return ::handed; }

auto SOUND::RENDER::sounded(const String &node)
  -> const Vector<Vector<AUDIO::PLUGIN::Sample>> & {
  static const Vector<Vector<AUDIO::PLUGIN::Sample>> nothing;
  const Whole stood = GRAPH::PLAN::at(node);
  return stood < carried().size() ? carried()[stood].lanes : nothing;
}

auto SOUND::RENDER::landed(const String &node, Whole in)
  -> const Vector<Vector<AUDIO::PLUGIN::Sample>> & {
  static const Vector<Vector<AUDIO::PLUGIN::Sample>> nothing;
  const Whole stood = GRAPH::PLAN::at(node);
  if (stood >= carried().size() || in >= carried()[stood].ins.size())
    return nothing;
  return carried()[stood].ins[in];
}

auto SOUND::RENDER::block(const Walk &walk, Whole frames) -> Flag {
  CUTS::owed();
  const GRAPH::Plan &plan = GRAPH::played();
  if (!plan.whole) return false;
  GRAPH::take();
  const Pass pass = ::passed(walk, frames, plan.count);
  LATE::opened(frames);
  TAP::adopt();
  ::handed = 0;
  STAGE::opened(pass);
  for (const Whole node : plan.order) {
    gather(node, pass);
    const Node &held = plan.nodes[node];
    if (held.seat != Node::PLUGIN) continue;
    if (held.quiet)
      hushed(node, frames);
    else
      plugged(node, frames);
  }
  STAGE::closed(frames);
  if (walk.start != NONE) TAP::fed(walk, frames);
  return true;
}
