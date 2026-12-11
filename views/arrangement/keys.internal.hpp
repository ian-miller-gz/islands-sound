// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../timeline.hpp"
#include "../views.hpp"
#include "arrangement.internal.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

auto picked(GUI::Handle page) -> Whole;

struct Copied {
  String root;
  Whole lane = 0, kind = 0, band = 0;
  SOUND::ARRANGEMENT::TRACK::LANE::Clip span;
};

auto clipboard() -> const Vector<Copied> &;

void copy(GUI::Handle page);

void cut(GUI::Handle page);

void paste(GUI::Handle page);

auto pasted(const Vector<Row> &seats, Whole at) -> Flag;

void duplicate(GUI::Handle page);

void divide(GUI::Handle page);

void rename(GUI::Handle page);

void rename(GUI::Handle page, Whole row);

void renaming(GUI::Handle page);

void all(GUI::Handle page);

void none(GUI::Handle page);

void later(GUI::Handle page);
void earlier(GUI::Handle page);
void after(GUI::Handle page);
void before(GUI::Handle page);

auto acted(GUI::Handle page, const INPUT::KEYS::Event &key) -> Flag;

}  // namespace SOUND::VIEWS::ARRANGEMENT
