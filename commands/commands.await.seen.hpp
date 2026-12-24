// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "commands.await.hpp"

namespace SOUND::COMMANDS::AWAIT {

struct Seen {
  struct Row {
    TIMELINE::Placed at;
    ARRANGEMENT::TRACK::LANE::Clip clip;
    Whole stirred = 0;
  };
  Vector<Row> rows;
  Vector<String> roots;
};

auto seen(const Vector<TIMELINE::Placed> &clips) -> Seen;

auto unmoved(const Seen &was) -> Flag;

auto lost(const Vector<TIMELINE::Placed> &clips) -> String;

auto bare(const Vector<TIMELINE::Placed> &clips) -> Flag;

}  // namespace SOUND::COMMANDS::AWAIT
