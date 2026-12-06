// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/nga.hpp>

#include "signals.runs.hpp"

namespace SOUND::VIEWS::SIGNALS {

void bend();

void bow(Whole row, Float bend);

auto bowed(Whole row) -> Float;

auto held() -> Whole;

auto closed(const Vector<Point> &rows, Whole row) -> Whole;

void traced(
  GUI::Handle page, const String &id, const Vector<Point> &rows, Whole row);

void segments(SHELL::Session &session);

auto weight(GUI::Handle page) -> Float;

void repeats(GUI::Handle page);
void repeats(SHELL::Session &session);

void handles();

auto handle(Whole row) -> String;

auto handled(const String &id) -> Whole;

auto handled() -> Whole;

auto travelled(Whole row) -> Float;

void unseat(Whole row);

auto bendable(const Vector<Point> &rows, Whole row) -> Flag;

auto middle(const Vector<Point> &rows, Whole row, GUI::Extent size)
  -> GUI::Position;

void chosen(SHELL::Session &session);

void placed(GUI::Handle page);

namespace SHED {

void handles();
void repeats();

}  // namespace SHED

namespace BEND {

auto menu(const GUI::NGA::Ask &ask) -> Flag;

}  // namespace BEND

}  // namespace SOUND::VIEWS::SIGNALS
