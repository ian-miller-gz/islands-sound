// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.instance.hpp"
#include "graph.intake.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

const GRAPH::Intake NOTHING;

auto takes(const String &node, Whole out) -> Flag {
  const Whole stood = GRAPH::at(node);
  if (stood == NONE) return false;
  const Node &held = GRAPH::held().nodes[stood];
  if (held.seat == Node::PLUGIN) return out == NONE;
  return held.seat == Node::ROOT && out < held.outs.size();
}

}  // namespace

auto SOUND::GRAPH::vetted(const String &node, Whole parameter) -> STRING::Hot {
  const Whole stood = at(node);
  if (stood == NONE) return VETTED::NODE;
  const Stand &stand = GRAPH::stand(stood);
  if (stand.offer == nullptr || stand.instance == nullptr)
    return VETTED::PLUGIN;
  const AUDIO::PLUGIN::Plug &surface = *stand.offer->surface;
  if (
    surface.parameters == nullptr ||
    parameter >= surface.parameters(stand.instance))
    return VETTED::PARAMETER;
  return VETTED::CLEAN;
}

auto SOUND::GRAPH::dial(
  const String &node, Whole at, Whole parameter, Float value, Whole channel)
  -> STRING::Hot {
  const STRING::Hot why = vetted(node, parameter);
  if (why[0] != '\0') return why;
  Vector<AUDIO::PLUGIN::Event> &run = written(stand(GRAPH::at(node))).dialled;
  ordered(
    run, {AUDIO::PLUGIN::Event::CONTROLLER, at, parameter, value, channel});
  return "";
}

auto SOUND::GRAPH::PLAN::dialled(Whole node)
  -> const Vector<AUDIO::PLUGIN::Event> & {
  static const Vector<AUDIO::PLUGIN::Event> nothing;
  const Vector<Stand *> &stands = played().stands;
  return node < stands.size() ? walked(*stands[node]).dialled : nothing;
}

auto SOUND::GRAPH::remembered(const String &node, Whole parameter) -> Float {
  if (const Handed *turn = INTAKE::awaited(handed(node), parameter);
      turn != nullptr)
    return turn->edge.value;
  return INSTANCE::held(node, parameter);
}

auto SOUND::GRAPH::hand(const String &node, Whole parameter, Float value)
  -> STRING::Hot {
  const STRING::Hot why = vetted(node, parameter);
  if (why[0] != '\0') return why;
  append(
    stand(at(node)),
    {NONE, {AUDIO::PLUGIN::Event::CONTROLLER, 0, parameter, value}});
  return "";
}

auto SOUND::GRAPH::hand(
  const String &node, Whole out, const AUDIO::PLUGIN::Event &edge,
  Whole arrived) -> Flag {
  if (!::takes(node, out)) return false;
  append(stand(at(node)), {out, edge, arrived});
  return true;
}

void SOUND::GRAPH::hush(const String &node) {
  const Whole stood = at(node);
  if (stood == NONE) return;
  for (Whole pitch = 0; pitch < PITCHES; ++pitch)
    append(stand(stood), {NONE, {AUDIO::PLUGIN::Event::NOTE_OFF, 0, pitch, 0}});
}

auto SOUND::GRAPH::handed(const String &node) -> const Intake & {
  const Whole stood = at(node);
  return stood == NONE ? ::NOTHING : stand(stood).held;
}
