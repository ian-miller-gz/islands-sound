// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../stock.hpp"

namespace SOUND::COMMANDS::AUTOMATE {

constexpr STRING::Hot ACT = "map";

struct Seat {
  Whole track = NONE, lane = NONE, placement = NONE;
};

auto holder(const String &node) -> Whole;

auto named(const Address &address) -> String;

auto standing(const Address &address) -> Seat;

auto make(const Address &address) -> Seat;

auto driven(Whole track, Whole lane) -> Address;

auto mapped(Whole track, Whole lane, const String &node) -> Flag;

void apart(Whole track, Whole lane);

auto aim(Whole track, Whole lane, const Address &address) -> Flag;

auto devices(const String &root) -> Vector<String>;

auto loose(Whole track, Whole lane) -> Flag;

}  // namespace SOUND::COMMANDS::AUTOMATE
