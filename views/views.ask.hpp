// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::ASK {

struct Plate {
  String head, note;
  Vector<String> doors;
  Flag grave = false;
};

void raise(STRING::Hot whose, const Plate &plate);

auto taken(STRING::Hot whose) -> Whole;

auto standing() -> Flag;

auto busy() -> Flag;

void frame();

auto stated() -> String;

}  // namespace SOUND::VIEWS::ASK

namespace SOUND::VIEWS::TOLD {

void say(const String &lines);

void frame();

auto stated() -> String;

}  // namespace SOUND::VIEWS::TOLD
