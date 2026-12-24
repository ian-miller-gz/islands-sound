// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../../score.hpp"

namespace SOUND::VIEWS::ROLL {

struct Aim {
  Whole stock = NONE, from = 0, opens = 0;
  Whole closes = 0, turns = 0;
};
auto aimed() -> Aim;
auto aimed(Whole at) -> Aim;
auto aimed(Whole track, Whole at) -> Aim;
void aimed(SHELL::Session &session);

auto claimed(Whole pulse) -> Aim;
auto claimed(Whole track, Whole pulse) -> Aim;

auto laned(Whole track) -> Whole;

auto room(const Aim &aim, Whole pulse) -> Whole;

constexpr auto inside(const Aim &aim, Whole pulse) -> Whole {
  const Whole into =
    pulse > aim.opens ? aim.from + (pulse - aim.opens) : aim.from;
  return aim.turns == 0 ? into : into % aim.turns;
}

}  // namespace SOUND::VIEWS::ROLL
