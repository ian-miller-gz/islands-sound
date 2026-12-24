// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.split.regions.hpp"
#include "views.tools.hpp"

namespace SOUND::VIEWS::TOOLS {

struct Part {
  String kind, id, parent;
};

auto parts() -> const Vector<Part> &;

auto standing(GUI::Handle page) -> Vector<String>;

auto plate(GUI::Handle page) -> GUI::Extent;

auto window(GUI::Handle page) -> GUI::Extent;

auto gripped() -> Flag;

void drag(GUI::Handle page);

void dropped();

auto rest(GUI::Handle page, GUI::Position at) -> GUI::Position;

auto sunk(GUI::Handle page, GUI::Position at) -> GUI::Position;

void bar(GUI::Handle page);

auto deep(GUI::Handle page) -> Float;

void sized(GUI::Handle page, Float deep, Flag clipped);

void press(GUI::Handle page);

auto creased(GUI::Handle page, Float full) -> Flag;

auto within(GUI::Handle page, GUI::Position at) -> GUI::Position;

void ghost(GUI::Handle page, const Vector<String> &ids);

void fade(GUI::Handle page, Float share);

}  // namespace SOUND::VIEWS::TOOLS
