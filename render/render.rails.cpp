// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "render.rails.hpp"

namespace SOUND::RENDER::STRUCK {
namespace {

constexpr Whole RAILS = 256;

auto roomy() -> Vector<Rail> {
  Vector<Rail> held;
  held.reserve(RAILS);
  return held;
}

Vector<Rail> rails = roomy();

auto playing(Whole number) -> Flag {
  for (const Node &node : GRAPH::played().nodes)
    if (
      node.seat == Node::ROOT &&
      std::ranges::contains(node.outs, number, &Port::number))
      return true;
  return false;
}

auto numbered(Whole number) -> Rail & {
  if (Rail *stood = found(number)) return *stood;
  if (rails.size() >= RAILS)
    std::erase_if(rails, [](const Rail &one) { return !playing(one.number); });
  rails.push_back({.number = number});
  return rails.back();
}

}  // namespace

auto found(Whole number) -> Rail * {
  const auto stood = std::ranges::find(rails, number, &Rail::number);
  return stood == rails.end() ? nullptr : &*stood;
}

auto rail(const String &root, Whole out) -> Rail & {
  const Whole node = GRAPH::PLAN::at(root);
  if (node == NONE) return numbered(NONE);
  return numbered(GRAPH::played().nodes[node].outs[out].number);
}

void cleared() { rails.clear(); }

}  // namespace SOUND::RENDER::STRUCK
