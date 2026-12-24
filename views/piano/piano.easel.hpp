// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/stroke.hpp>

#include "piano.internal.hpp"
#include "piano.notes.hpp"

namespace SOUND::VIEWS::ROLL {

void easel();
void easel(SHELL::Session &session);

void begun(GUI::Handle page, const GUI::SAC::STROKE::Cell &cell);
void painted(GUI::Handle page, const Vector<GUI::SAC::STROKE::Cell> &cells);
auto ended(GUI::Handle page, const GUI::SAC::STROKE::Cell &cell, Flag dragged)
  -> Flag;

}  // namespace SOUND::VIEWS::ROLL

namespace SOUND::VIEWS::ROLL::EASEL {

struct Cell {
  Integer at = 0, pitch = 0;
};

constexpr STRING::Hot PAINTED = "paint";

constexpr Float NARROW = STEP;

constexpr Float SHALLOW = STEP / 4.0f;

auto narrow() -> Float;

auto shallow() -> Float;

auto paged(GUI::Position point) -> Cell;

auto celled(const GUI::SAC::STROKE::Cell &cell) -> Cell;

auto held(const Score &score, const Cell &cell, Whole at, Whole span) -> Whole;

void said(GUI::Handle page, const String &text);

void open(const Cell &cell);

auto fielded(GUI::Handle page, Float x) -> Flag;

auto asked(GUI::Handle page, const String &board) -> GUI::NGA::Ask;

auto penned(const GUI::NGA::Ask &at) -> Pip;

void ghost(GUI::Handle page, Flag drawing);
void ghost(SHELL::Session &session);

auto hinted() -> Pip;

void stand(GUI::Handle page);

void doors();

}  // namespace SOUND::VIEWS::ROLL::EASEL

namespace SOUND::VIEWS::ROLL::SHED {
void pencil();
}  // namespace SOUND::VIEWS::ROLL::SHED
