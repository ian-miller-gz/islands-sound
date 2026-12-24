// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../melody.hpp"

namespace SOUND::COMMANDS::SING {

constexpr STRING::Hot ACT = "write notes";

struct Seat {
  Whole track = NONE, lane = NONE, placement = NONE;
};

struct Target {
  enum Kind : Whole { TRACK, FRESH, LANE };
  Whole kind = TRACK;
  Whole lane = NONE;
  auto operator==(const Target &) const -> Flag = default;
};

auto begin(const Seat &seat) -> Flag;

void tend();

void cancel();

auto held() -> Flag;

auto seat() -> Seat;

auto read() -> const MELODY::Line *;

auto done() -> Whole;

auto place() -> MELODY::Place;

auto targets() -> Vector<Target>;
auto offered() -> Target;

auto named() -> String;

auto write(const Target &target, const MELODY::Fit &fit, const String &track)
  -> Seat;

auto landed() -> Seat;

auto played(Whole track, Whole lane) -> Flag;

auto laned(Whole track) -> Whole;

auto tracked(const String &name) -> Seat;

}  // namespace SOUND::COMMANDS::SING
