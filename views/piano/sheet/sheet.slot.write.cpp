// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.page.hpp"

void SOUND::VIEWS::ROLL::SHEET::SLOT::write(
  GUI::Handle page, STRING::Hot id, const INK::Glyph &one) {
  const Float size = one.size, wide = Float(one.text.size()) * size;
  GUI::set(page, id, GUI::Text{one.text.c_str()});
  GUI::set(page, id, GUI::Position{one.x, one.y - BASELINE * size});
  GUI::set(page, id, GUI::Size{size});
  GUI::set(page, id, GUI::Extent{wide, size});
}

void SOUND::VIEWS::ROLL::SHEET::SLOT::write(
  GUI::Handle page, STRING::Hot id, const INK::Block &one) {
  GUI::set(page, id, GUI::Position{one.x, one.y});
  GUI::set(page, id, GUI::Extent{one.wide, one.deep});
}

void SOUND::VIEWS::ROLL::SHEET::SLOT::write(
  GUI::Handle page, STRING::Hot id, const INK::Line &one) {
  GUI::set(page, id, GUI::Position{one.x, one.y});
  GUI::set(page, id, GUI::Ends{{one.across, one.down}});
  GUI::set(page, id, GUI::Border{one.weight});
  GUI::set(page, id, GUI::Shape{one.run});
}
