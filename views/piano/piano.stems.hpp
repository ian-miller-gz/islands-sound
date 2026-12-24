// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "piano.places.hpp"
#include "piano.spaces.hpp"

namespace SOUND::VIEWS::ROLL::STAFF {

struct Stem {
  Whole at = 0;
  Integer from = 0;
  Float tip = 0.0f;
  Flag foot = false;
};

namespace GET {
auto stems() -> const Vector<Stem> &;
}  // namespace GET

auto centred(Integer place) -> Float;

void stemmed();

void upright(Flag moved);

namespace SHED {
void stemmed();
void upright();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL::STAFF
