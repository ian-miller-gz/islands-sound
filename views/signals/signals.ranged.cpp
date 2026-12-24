// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../graph.hpp"
#include "../../kind.hpp"
#include "../../plugin.hpp"
#include "signals.plotted.hpp"

namespace {
using namespace SOUND;

auto describes(AUDIO::PLUGIN::Control &out) -> Flag {
  if (VIEWS::SIGNALS::paged() == KIND::LOGIC) {
    const Address aim = VIEWS::SIGNALS::addressed();
    return !aim.node.empty() &&
           GRAPH::INSTANCE::described(aim.node, aim.parameter, out);
  }
  const String node = VIEWS::SIGNALS::governs();
  const Whole number = VIEWS::SIGNALS::number();
  if (!node.empty()) return GRAPH::INSTANCE::described(node, number, out);
  return GRAPH::described(VIEWS::SIGNALS::mapped(), number, out);
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::orphaned() -> Flag {
  AUDIO::PLUGIN::Control published;
  return paged() == KIND::LOGIC && !addressed().node.empty() &&
         !::describes(published);
}

auto SOUND::VIEWS::SIGNALS::ranged() -> Range {
  AUDIO::PLUGIN::Control published;
  if (!::describes(published) || published.most <= published.least) return {};
  return {.least = published.least, .most = published.most, .bound = true};
}

auto SOUND::VIEWS::SIGNALS::choices() -> Vector<String> {
  AUDIO::PLUGIN::Control published;
  if (!::describes(published) || published.steps == 0) return {};
  if (published.labels.size() == published.steps + 1) return published.labels;
  return {};
}

auto SOUND::VIEWS::SIGNALS::unit() -> String {
  AUDIO::PLUGIN::Control published;
  return ::describes(published) ? published.unit : String();
}

auto SOUND::VIEWS::SIGNALS::delivered(Float value) -> Float {
  AUDIO::PLUGIN::Control published;
  if (!::describes(published)) return value;
  return paged() == KIND::LOGIC ? PLUGIN::linear(published, value)
                                : PLUGIN::scaled(published, value);
}

auto SOUND::VIEWS::SIGNALS::read(Float value) -> Float {
  AUDIO::PLUGIN::Control published;
  const Float scale = ::describes(published) ? PLUGIN::percent(published) : 1;
  return delivered(value) * scale;
}

auto SOUND::VIEWS::SIGNALS::crossed(Float quantity) -> Float {
  const Range range = ranged();
  const Float drawn = range.bound ? (quantity - range.least) /
                                      (range.most - range.least) * Float(FULL)
                                  : quantity;
  return std::clamp(drawn, 0.0f, Float(FULL));
}
