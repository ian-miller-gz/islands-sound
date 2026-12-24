// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../../kind.hpp"
#include "easel.draft.hpp"

namespace {
using namespace SOUND;
using VIEWS::SIGNALS::Aim;

auto covers(const Aim &aim, Whole at) -> Flag {
  const Aim there = VIEWS::SIGNALS::aimed(at);
  return there.stock == aim.stock && there.opens == aim.opens;
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::DRAFT::stepped(Whole frame) -> Whole {
  const Whole step = division();
  const Whole before = WARP::floored(frame, step);
  const Aim aim = aimed(frame);
  if (aim.stock == NONE) return before;
  const Whole line = WARP::snapped(frame, step);
  if (::covers(aim, line)) return line;
  const Whole other = line > before ? before : WARP::ceiled(frame + 1, step);
  return ::covers(aim, other) ? other : aim.opens;
}

auto SOUND::VIEWS::SIGNALS::level(Float y) -> Float {
  return std::clamp(Float(FULL) - y / STEP, 0.0f, Float(FULL));
}

auto SOUND::VIEWS::SIGNALS::figured(Float value) -> Float {
  return paged() == KIND::LOGIC ? value : std::round(value);
}
