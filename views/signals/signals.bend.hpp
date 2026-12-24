// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/nga.hpp>

#include "signals.runs.hpp"

namespace SOUND::VIEWS::SIGNALS {

void bend();

void bow(Whole row, Float bend);

auto bowed(const Vector<Point> &rows, Whole row) -> Float;

auto carrying(GUI::Handle page) -> Flag;

auto drawn() -> Vector<Point>;

auto held() -> Whole;

auto closed(const Vector<Point> &rows, Whole row) -> Whole;

void traced(
  GUI::Handle page, const String &id, const Vector<Point> &rows, Whole row);

void segments(SHELL::Session &session);

auto weight(GUI::Handle page) -> Float;

void repeats(GUI::Handle page);
void repeats(SHELL::Session &session);

void handles(const Vector<Point> &rows);

auto handle(Whole row) -> String;

auto handled(const String &id) -> Whole;

auto handled() -> Whole;

auto travelled(Whole row) -> Float;

void unseat(Whole row);

auto bendable(const Vector<Point> &rows, Whole row) -> Flag;

auto middle(const Vector<Point> &rows, Whole row, GUI::Extent size)
  -> GUI::Position;

void chosen(SHELL::Session &session);

struct Leaving {
  Whole stock = NONE, index = NONE;
};

auto joined(const Vector<Whole> &rows) -> Vector<Leaving>;

auto wearing(const Vector<Leaving> &segments, Whole shape) -> Whole;

void reshape(const Vector<Leaving> &segments, Whole shape);

void placed(GUI::Handle page);

namespace SHED {

void handles();
void repeats();

}  // namespace SHED

namespace BEND {

auto menu(const GUI::NGA::Ask &ask) -> Flag;

}  // namespace BEND

}  // namespace SOUND::VIEWS::SIGNALS
