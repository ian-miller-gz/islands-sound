// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

namespace SOUND::VIEWS::ROLL {

auto margin() -> Float;

namespace PAPER {

struct Bed {
  String id;
  Whole count = 0;
  STRING::Hot wash = "";
};

void range(const Bed &bed);

auto washed() -> Whole;

void state(SHELL::Session &session);

}  // namespace PAPER

namespace STAFF {

auto rule(Whole line) -> String;

}  // namespace STAFF

}  // namespace SOUND::VIEWS::ROLL
