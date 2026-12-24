// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../commands.hpp"
#include "../control.hpp"
#include "../graph.hpp"
#include "../history.hpp"
#include "../session.hpp"
#include "commands.change.hpp"

namespace {
using namespace SOUND;
namespace PRESETS = SOUND::COMMANDS::PRESETS;

auto standing(const Address &address) -> Float {
  for (const Value &value : CONTROL::held())
    if (CONTROL::same(value.address, address)) return value.value;
  return GRAPH::remembered(address.node, address.parameter);
}

auto turned(const String &node, Whole parameter, Float value) -> Flag {
  const Address address = {.node = node, .parameter = parameter};
  if (::standing(address) == value) return false;
  CONTROL::SCRIPT::release(address);
  if (!COMMANDS::CHANGE::redialled(node, parameter, value)) return false;
  COMMANDS::overrule(node, parameter);
  return true;
}

auto resting(const String &node, Whole parameter) -> Float {
  AUDIO::PLUGIN::Control published;
  if (GRAPH::INSTANCE::described(node, parameter, published))
    return published.resting;
  return ::standing({.node = node, .parameter = parameter});
}

void whole(const String &node, Vector<Float> &values) {
  for (Whole at = values.size(); at < GRAPH::INSTANCE::parameters(node); ++at)
    values.push_back(::resting(node, at));
}

}  // namespace

auto SOUND::COMMANDS::PRESETS::plug(const String &node) -> String {
  const Whole at = GRAPH::at(node);
  if (at == NONE || GRAPH::rooted(node) || GRAPH::offered(node) == nullptr)
    return {};
  return GRAPH::held().nodes[at].plugin;
}

auto SOUND::COMMANDS::PRESETS::read(const String &node) -> Vector<Float> {
  Vector<Float> values;
  for (Whole at = 0; at < GRAPH::INSTANCE::parameters(node); ++at)
    values.push_back(::standing({.node = node, .parameter = at}));
  return values;
}

auto SOUND::COMMANDS::PRESETS::write(
  const String &node, const Vector<Float> &values, STRING::Hot act) -> Whole {
  const Whole count =
    std::min<Whole>(values.size(), GRAPH::INSTANCE::parameters(node));
  Whole moved = 0;
  HISTORY::begin();
  for (Whole at = 0; at < count; ++at) moved += ::turned(node, at, values[at]);
  if (moved != 0) HISTORY::act(act);
  HISTORY::end();
  return moved;
}

auto SOUND::COMMANDS::PRESETS::reset(const String &node) -> Whole {
  Vector<Float> values;
  ::whole(node, values);
  return write(node, values, RESET);
}

auto SOUND::COMMANDS::PRESETS::keep(const String &node, const String &name)
  -> Answer {
  if (plug(node).empty()) return {ABSENT, {}, false};
  const Answer unfit = COMMANDS::unfit(name);
  if (!unfit.done) return unfit;
  SESSION::PRESETS::keep(plug(node), name, read(node));
  return {};
}

auto SOUND::COMMANDS::PRESETS::load(const String &node, const String &name)
  -> STRING::Hot {
  Vector<Float> values;
  if (plug(node).empty()) return ABSENT;
  if (!SESSION::PRESETS::read(plug(node), name, values)) return UNKNOWN;
  ::whole(node, values);
  write(node, values, LOAD);
  return "";
}
