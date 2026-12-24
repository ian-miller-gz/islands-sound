// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::ARRANGEMENT {

void menu();

void sung();

auto lift(Whole track, Whole lane, Whole placement) -> Flag;

auto lifted(const Vector<Whole> &rows) -> Flag;

void keys();

void find(Whole stock);
void found();

void dropped();

}  // namespace SOUND::VIEWS::ARRANGEMENT
