// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../../score.hpp"

namespace SOUND::VIEWS::ROLL {

void keys();
void keys(SHELL::Session &session);

struct Keyed {
  Key key;
  Float from = 0.0f, to = 0.0f;
};

auto keyed(Float reach) -> Vector<Keyed>;

namespace GET {
auto reach() -> Float;
}  // namespace GET

auto dressed(Whole pitch, const Key &key) -> String;
auto named(Whole pitch) -> String;

auto rekeyed(Vector<Key> &held) -> Flag;

auto sectioned(STRING::Hot stem, Whole section, Whole pitch) -> String;

auto marked() -> Whole;

auto degreed(Whole pitch, Whole at) -> Whole;

namespace SHED {
void keys();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL
