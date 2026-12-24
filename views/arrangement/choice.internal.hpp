// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/stroke.hpp>

#include "boxes.internal.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

void choose();

void second(const GUI::SAC::STROKE::Gesture &gesture);

void navigated();

void added();

auto chosen() -> Vector<Whole>;

void chosen(const Vector<Whole> &rows);

void keeping();
void choosing(const Vector<Whole> &rows);
void kept(const Vector<Box> &was, const Vector<Whole> &rows);

auto mates(Whole row) -> Vector<Whole>;

auto rowed(Whole track, Whole lane, Whole placement) -> Whole;

void walk();

void marquee();

}  // namespace SOUND::VIEWS::ARRANGEMENT
