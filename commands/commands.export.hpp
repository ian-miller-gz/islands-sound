// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "commands.internal.hpp"

namespace SOUND::COMMANDS {

namespace TAIL {

constexpr Whole ROOMS = 2;

auto bounded() -> Flag;

auto room(Whole index) -> Whole;

auto rung(Vector<Vector<Float>> &lanes, Whole frames, Whole index) -> Flag;

}  // namespace TAIL

auto filed(Whole track, const String &path, Vector<Vector<Float>> &lanes)
  -> Export;

namespace EXPORTS {

struct Tally {
  Whole made = 0, clipped = 0, silent = 0, softened = 0;
  String refusals;
};

void refuse(Tally &tally, Whole track, const String &why);

auto resting() -> Whole;

void file(
  Tally &tally, Whole track, const String &path, Vector<Vector<Float>> &lanes);

auto said(const Tally &tally, Flag cancelled) -> String;
auto said(Whole track, Whole made, Whole asked) -> String;

constexpr Whole CENT = 100;

}  // namespace EXPORTS

}  // namespace SOUND::COMMANDS
