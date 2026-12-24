// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../control.hpp"
#include "../history.hpp"

namespace SOUND::COMMANDS::LANDED {

constexpr STRING::Hot ACT = "take";
constexpr STRING::Hot NAMED = "take-{}";
constexpr STRING::Hot RESTORED = "restore";
constexpr STRING::Hot DISCARDED = "discard";

auto named(Whole stock) -> Flag;

auto seated(CONTROL::Take &take, Whole row) -> CONTROL::Arm;

void noted(CONTROL::Take &take);

void sounded(CONTROL::Take &take);

void dialled(CONTROL::Take &take);

void ridden(CONTROL::Take &take);

auto recorded(Whole track, const Vector<ARRANGEMENT::TRACK::Lane> &stood)
  -> Flag;

auto laid(CONTROL::Take &take) -> Flag;

auto outtakes(Whole track, Whole lane)
  -> Vector<ARRANGEMENT::TRACK::LANE::Clip>;

auto shelved(
  Whole track, Whole lane, const Vector<ARRANGEMENT::TRACK::LANE::Clip> &stood)
  -> Vector<Placement>;

void reshelved(const Vector<Placement> &rows, Flag back);

void spared(const Edit &edit, Flag back);

}  // namespace SOUND::COMMANDS::LANDED
