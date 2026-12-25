// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../history.hpp"
#include "../timeline.hpp"
#include "commands.grid.hpp"

namespace SOUND::COMMANDS::AWAIT {

enum Why : Whole { LEFT, CHANGED, BARE };

struct Act {
  STRING::Hot name = "";
  Vector<TIMELINE::Placed> clips;
  void (*run)(const Vector<TIMELINE::Placed> &clips) = nullptr;
  auto (*dropped)(Whole why) -> Flag = nullptr;
  Flag sounding = true;
  Flag complete = false;
};

void ask(const Act &act);

void quantize(const TIMELINE::Placed &at, const Grid &grid, Float sense);
void join(Whole track, Whole lane, const Vector<Whole> &rows);

void split(const Vector<Placement> &seats, Whole at);

void tend();

void cancel();

auto held() -> STRING::Hot;

auto told() -> String;

auto stand(const Vector<TIMELINE::Placed> &clips, Flag complete = false)
  -> Flag;

auto song(const Vector<TIMELINE::Placed> &only = {})
  -> Vector<TIMELINE::Placed>;

}  // namespace SOUND::COMMANDS::AWAIT
