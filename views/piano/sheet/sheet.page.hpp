// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.ink.types.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

void paged();

void pointed();

void sheet(SHELL::Session &session);

namespace SHED {
void page();
}  // namespace SHED

struct Worn {
  Vector<Whole> chosen, lifted;
  auto operator==(const Worn &) const -> Bool = default;
};
auto worn() -> Worn;

auto strays() -> INK::Page;

void floated(INK::Page &page, const Pip &pip, GUI::Position at, Whole ink);

auto dressed(const INK::Page &page, const Worn &worn) -> INK::Page;

namespace SLOT {

struct Slot {
  Whole row = NONE, made = 0;
  INK::Page page;
  Worn worn;
  Vector<INK::Glyph> glyphs;
  Vector<INK::Block> blocks;
  Vector<INK::Line> lines;
};

void lay(Whole at, Slot &slot, const INK::Page &page);

void drop(Whole at, Slot &slot);

void write(GUI::Handle page, STRING::Hot id, const INK::Glyph &one);
void write(GUI::Handle page, STRING::Hot id, const INK::Block &one);
void write(GUI::Handle page, STRING::Hot id, const INK::Line &one);

}  // namespace SLOT

}  // namespace SOUND::VIEWS::ROLL::SHEET
