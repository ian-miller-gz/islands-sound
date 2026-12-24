// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.instance.hpp"
#include "graph.hpp"

namespace {
using namespace SOUND;

struct Seated {
  const AUDIO::PLUGIN::Plug *plug = nullptr;
  void *instance = nullptr;
  Whole count = 0;
};

auto seated(const String &node) -> Seated {
  const PLUGIN::Offer *offer = GRAPH::offered(node);
  void *instance = GRAPH::instance(node);
  if (offer == nullptr || instance == nullptr) return {};
  const AUDIO::PLUGIN::Plug *plug = offer->surface;
  if (plug == nullptr || plug->parameters == nullptr) return {};
  return {
    .plug = plug, .instance = instance, .count = plug->parameters(instance)};
}

}  // namespace

auto SOUND::GRAPH::INSTANCE::parameters(const String &node) -> Whole {
  return ::seated(node).count;
}

auto SOUND::GRAPH::INSTANCE::described(
  const String &node, Whole parameter, AUDIO::PLUGIN::Control &out) -> Flag {
  const ::Seated held = ::seated(node);
  return parameter < held.count && held.plug->control != nullptr &&
         held.plug->control(held.instance, parameter, out);
}

auto SOUND::GRAPH::INSTANCE::described(const String &node, Whole parameter)
  -> AUDIO::PLUGIN::Control {
  AUDIO::PLUGIN::Control published;
  if (!described(node, parameter, published)) return {};
  return published;
}

auto SOUND::GRAPH::INSTANCE::named(const String &node, Whole parameter)
  -> String {
  const ::Seated held = ::seated(node);
  if (parameter >= held.count || held.plug->name == nullptr) return {};
  return held.plug->name(held.instance, parameter);
}

auto SOUND::GRAPH::INSTANCE::reading(const String &node, Whole parameter)
  -> String {
  const ::Seated held = ::seated(node);
  if (parameter >= held.count || held.plug->reading == nullptr) return {};
  return held.plug->reading(held.instance, parameter);
}

auto SOUND::GRAPH::INSTANCE::held(const String &node, Whole parameter)
  -> Float {
  const PLUGIN::Offer *offer = GRAPH::offered(node);
  if (offer == nullptr || offer->surface->held == nullptr) return 0.0f;
  return offer->surface->held(GRAPH::instance(node), parameter);
}
