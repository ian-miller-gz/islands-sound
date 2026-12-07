// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>

#include "../../graph.hpp"
#include "../../kind.hpp"
#include "../../render.hpp"
#include "../../text.hpp"
#include "../lane/lane.mark.hpp"
#include "signals.plotted.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NOTHING = "lane.number.name.nothing";
constexpr STRING::Hot MISSING = "lane.number.name.missing";
constexpr Float THOUSAND = 1000.0f;
constexpr Float TENTHS = 10.0f;
constexpr Float HALF = 0.5f;
constexpr Float WHOLE = TENTHS - HALF / TENTHS;
constexpr Float ONE = 1.0f - HALF / (TENTHS * TENTHS);

auto figures(Float value) -> String {
  const Float size = std::fabs(value);
  if (size >= ::WHOLE) return std::format("{:.0f}", value);
  if (size >= ::ONE)
    return std::format("{:g}", std::round(value * ::TENTHS) / ::TENTHS);
  return std::format("{:.2g}", value);
}

auto counted(const String &node, const String &plugin) -> Whole {
  return node.empty() ? GRAPH::parameters(plugin) : VIEWS::parameters(node);
}

auto spelled(const String &node, const String &plugin, Whole number) -> String {
  return node.empty() ? GRAPH::named(plugin, number)
                      : VIEWS::named(node, number);
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::laned() -> Whole {
  return LANE::edited(paged()).lane;
}

auto SOUND::VIEWS::SIGNALS::mapped() -> String {
  const Whole lane = laned();
  return lane == NONE ? String() : RENDER::mapped(attended(), lane);
}

auto SOUND::VIEWS::SIGNALS::governs() -> String {
  const Whole lane = laned();
  return lane == NONE ? String() : RENDER::governs(attended(), lane);
}

auto SOUND::VIEWS::SIGNALS::named() -> String {
  if (paged() != KIND::LOGIC) return ::spelled(governs(), mapped(), number());
  const Address aim = addressed();
  if (aim.node.empty()) return TEXT::get(::NOTHING);
  if (orphaned()) return TEXT::fill(::MISSING, aim.node);
  return std::format("{} {}", aim.node, VIEWS::named(aim.node, aim.parameter));
}

auto SOUND::VIEWS::SIGNALS::compact(Float value) -> String {
  if (std::fabs(value) >= ::THOUSAND - ::HALF)
    return ::figures(value / ::THOUSAND) + "k";
  return ::figures(value);
}

auto SOUND::VIEWS::SIGNALS::spoken(Float value) -> String {
  return std::format("{:g}", read(value));
}

auto SOUND::VIEWS::SIGNALS::worded() -> Vector<Word> {
  const String node = governs(), plugin = mapped();
  const Whole listed = ::counted(node, plugin);
  Vector<Word> run;
  for (Whole number = 0; number <= FULL; ++number)
    if (number < listed)
      run.push_back(
        {.number = number, .name = ::spelled(node, plugin, number)});
  for (Whole number = 0; number <= FULL; ++number)
    if (number >= listed) run.push_back({.number = number});
  return run;
}
