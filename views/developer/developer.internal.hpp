// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/roster.hpp>

#include "../../proposals.hpp"
#include "../views.letters.hpp"
#include "../views.split.hpp"
#include "developer.hpp"

namespace SOUND::VIEWS::DEVELOPER {

struct Control {
  String id;
  Flag below = false;
  auto operator==(const Control &) const -> Flag = default;
};

auto chosen() -> const Control &;

void choose(const Control &control);

auto page(const Control &control) -> GUI::Handle;

namespace PAGE {
enum : Whole { CONTROL, CONSTANT, CHANGE };
}

auto paged() -> Whole;
void paged(Whole page);

void say(const String &line, const String &whole = "");

auto number(Float value) -> String;

auto number(const String &run, Float &value) -> Flag;

}  // namespace SOUND::VIEWS::DEVELOPER

namespace SOUND::VIEWS::DEVELOPER::PICK {

auto standing() -> Flag;

void latch(Flag on);

auto latched() -> Flag;

auto stack(GUI::Position point) -> Vector<Control>;

auto over() -> const Control &;

void frame();

void beneath();

}  // namespace SOUND::VIEWS::DEVELOPER::PICK

namespace SOUND::VIEWS::DEVELOPER::LAID {

void all();

void page(GUI::Handle page);

void dressed(GUI::Handle page, const PROPOSALS::Change &change);

void over(GUI::Handle page);

void back();

}  // namespace SOUND::VIEWS::DEVELOPER::LAID
