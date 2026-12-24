// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::TOOLS {

constexpr STRING::Hot HANDLE = "tools.handle";
constexpr STRING::Hot PALETTE = "tools.palette";
constexpr STRING::Hot BARE = "none";

auto page() -> GUI::Handle;

auto serves() -> Flag;

auto set() -> STRING::Hot;

void show(STRING::Hot stem, Flag on);

void lay(GUI::Handle page);

void widen(GUI::Handle page, Float width);

void seat();

void settle();

void place(GUI::Position at);

void dock(Flag on);

void fold(Flag on);

void hold(GUI::Handle page);

void state(SHELL::Session &session);

void keep(FIELDS::Map &face);

void restore(const FIELDS::Map &face);

auto over() -> Flag;

auto holds(STRING::Hot id) -> Flag;

struct Shown {
  Float value = 0.0f;
  Flag known = false;
};

void sync(GUI::Handle page, STRING::Hot cell, Float &own, Shown &shown);

}  // namespace SOUND::VIEWS::TOOLS

namespace SOUND::VIEWS::TOOLS::GET {

auto place() -> GUI::Position;

auto stand() -> GUI::Position;

auto docked() -> Flag;

auto folded() -> Flag;

auto creased() -> Flag;

}  // namespace SOUND::VIEWS::TOOLS::GET
