// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../timeline.hpp"
#include "views.attention.hpp"

namespace SOUND::VIEWS::PULL {

void watch();

void stand(const String &id);

auto abandoned(const String &id) -> Flag;

auto standing(const String &id) -> Flag;

auto pressing() -> Flag;

struct Lent {
  ATTENTION::Mark mark;
  Whole row = NONE;
  ARRANGEMENT::TRACK::LANE::Clip clip;
};

void lend(const String &id, const Lent &lent);

auto lent(const ATTENTION::Mark &mark, Whole row)
  -> const ARRANGEMENT::TRACK::LANE::Clip *;

}  // namespace SOUND::VIEWS::PULL
