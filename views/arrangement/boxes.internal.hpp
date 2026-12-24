// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../constants.hpp"
#include "../../score.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

inline const CONSTANTS::Constant GRIP{
  "arrangement.grip", "Clip end grip", 6.0f, 2.0f, 24.0f};

struct Box {
  Whole track = 0, lane = 0, band = 0, kind = 0, placement = 0, stock = NONE,
        at = 0, from = 0, frames = 0;
  auto operator==(const Box &) const -> Bool = default;
};

auto boxes() -> const Vector<Box> &;

auto boxed(Float across, Float down) -> Whole;

auto marked(Whole stock, const String &name) -> String;

auto drawn() -> Vector<Box>;

struct Sight {
  Flag whole = true;
  Float west = 0.0f, east = 0.0f, north = 0.0f, south = 0.0f;
};

auto sight() -> Sight;

auto within(const Sight &sight, const Box &box) -> Flag;

void ends(const Vector<Box> &stand);

auto gripped(Whole frames) -> Flag;
auto gripped(const Box &box) -> String;

}  // namespace SOUND::VIEWS::ARRANGEMENT
