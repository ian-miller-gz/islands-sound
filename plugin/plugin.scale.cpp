// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "plugin.hpp"

namespace {
using AUDIO::PLUGIN::Control;
namespace TAPER = SOUND::PLUGIN::TAPER;

constexpr STRING::Hot SWEPT[] = {"Hz", "s", "ms"};

auto landed(const Control &described, Float fraction) -> Float {
  const Float steps = Float(described.steps);
  const Float place = std::round(fraction * steps);
  return described.least + (described.most - described.least) * place / steps;
}

auto bent(const Control &described, Float fraction) -> Float {
  const Float least = described.least, most = described.most;
  if (SOUND::PLUGIN::taper(described) == TAPER::RATIO)
    return least * std::pow(most / least, fraction);
  return least + (most - least) * std::pow(fraction, TAPER::POWER);
}

auto straightened(const Control &described, Float value) -> Float {
  const Float least = described.least, most = described.most;
  if (SOUND::PLUGIN::taper(described) == TAPER::RATIO)
    return std::log(value / least) / std::log(most / least);
  return std::pow((value - least) / (most - least), 1.0f / TAPER::POWER);
}

}  // namespace

auto SOUND::PLUGIN::taper(const Control &described) -> Whole {
  const Float least = described.least, most = described.most;
  if (described.steps != 0 || most <= least || least < 0.0f)
    return TAPER::STRAIGHT;
  if (std::ranges::find(::SWEPT, described.unit) == std::end(::SWEPT))
    return TAPER::STRAIGHT;
  return least > 0.0f && most / least >= TAPER::WIDE ? TAPER::RATIO
                                                     : TAPER::CURVED;
}

auto SOUND::PLUGIN::linear(const Control &described, Float drawn) -> Float {
  if (described.most <= described.least) return drawn;
  const Float fraction = std::clamp(drawn, Float(0), FULL) / FULL;
  if (described.steps == 0)
    return described.least + (described.most - described.least) * fraction;
  return ::landed(described, fraction);
}

auto SOUND::PLUGIN::scaled(const Control &described, Float drawn) -> Float {
  if (taper(described) == TAPER::STRAIGHT) return linear(described, drawn);
  const Float fraction = std::clamp(drawn, Float(0), FULL) / FULL;
  if (fraction >= 1.0f) return described.most;
  return fraction <= 0.0f ? described.least : ::bent(described, fraction);
}

auto SOUND::PLUGIN::percent(const Control &described) -> Float {
  const Flag share = described.unit == SHARE::UNIT &&
                     described.most <= SHARE::MOST && described.steps == 0;
  return share ? SHARE::WHOLE : 1.0f;
}

auto SOUND::PLUGIN::placed(const Control &described, Float value) -> Float {
  const Float least = described.least, most = described.most;
  if (most <= least) return value;
  const Float held = std::clamp(value, least, most);
  if (taper(described) == TAPER::STRAIGHT)
    return (held - least) / (most - least) * FULL;
  return std::clamp(::straightened(described, held), 0.0f, 1.0f) * FULL;
}
