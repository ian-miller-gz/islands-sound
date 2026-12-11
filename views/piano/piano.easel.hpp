// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL::EASEL {

struct Cell {
  Integer at = 0, pitch = 0;
};

constexpr STRING::Hot PAINTED = "paint";

auto celled(const GUI::SAC::STROKE::Cell &cell) -> Cell;

auto held(const Score &score, const Cell &cell, Whole at, Whole span) -> Whole;

void said(GUI::Handle page, const String &text);

void open(const Cell &cell);

auto yielded(GUI::Handle page, const GUI::SAC::STROKE::Gesture &gesture)
  -> Flag;

auto fielded(GUI::Handle page, Float x) -> Flag;

auto asked(GUI::Handle page, const String &board) -> GUI::NGA::Ask;

auto penned(const GUI::NGA::Ask &at) -> Pip;

void ghost(GUI::Handle page, Flag drawing);
void ghost(SHELL::Session &session);

void stand(GUI::Handle page);

void doors();

}  // namespace SOUND::VIEWS::ROLL::EASEL

namespace SOUND::VIEWS::ROLL::SHED {
void pencil();
}  // namespace SOUND::VIEWS::ROLL::SHED
