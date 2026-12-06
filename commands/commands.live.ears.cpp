// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../control.hpp"
#include "../graph.hpp"
#include "../kind.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;
using CONTROL::MAP::Ear;

constexpr Whole ANY = 0;
constexpr Whole COUNTED = 1;

auto track(const String &node) -> String {
  return GRAPH::rooted(node) ? node : GRAPH::claimed(node);
}

auto ear(const String &input) -> Ear {
  const Whole channel = COMMANDS::channel(input);
  return {
    .device = GRAPH::device(input),
    .channel = channel == ::ANY ? NONE : channel - ::COUNTED};
}

auto ears(const String &node) -> Vector<Ear> {
  Vector<Ear> heard;
  const String root = ::track(node);
  if (!root.empty())
    for (const String &input : GRAPH::inputs(root, KIND::CONTROL))
      heard.push_back(::ear(input));
  for (const String &input : GRAPH::sources(node, KIND::CONTROL))
    heard.push_back(::ear(input));
  return heard;
}

[[maybe_unused]] const Flag scoped = CONTROL::MAP::scope(::ears);

}  // namespace
