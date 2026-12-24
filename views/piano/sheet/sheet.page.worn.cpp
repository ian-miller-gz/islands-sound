// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/carry.hpp>
#include <island/gui/seat.hpp>
#include <map>

#include "sheet.page.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;

auto dragged() -> Vector<Whole> {
  const GUI::Handle page = VIEWS::document();
  Vector<Whole> rows;
  if (GUI::SAC::CARRY::GET::carried(page).empty()) return rows;
  const String board = ROLL::board();
  for (Whole row = 0; row < ROLL::plates().size(); ++row) {
    const String id = GUI::SAC::SEAT::named(board.c_str(), row);
    if (GUI::SAC::CARRY::GET::dragged(page, id.c_str())) rows.push_back(row);
  }
  return rows;
}

auto renamed(const SHEET::Worn &now) -> SHEET::Worn {
  std::map<std::pair<Whole, Whole>, Whole> rows;
  const Vector<ROLL::Pip> &drawn = ROLL::plates();
  for (Whole row = drawn.size(); row-- > 0;)
    rows[{drawn[row].at, drawn[row].pitch}] = row;
  SHEET::Worn then;
  for (const SHEET::Sound &sound : SHEET::GET::sheet().source.sounds) {
    if (sound.row == NONE) continue;
    const auto held = rows.find({sound.at, sound.pitch});
    const Whole row = held == rows.end() ? NONE : held->second;
    if (row == NONE || std::ranges::binary_search(now.lifted, row))
      then.lifted.push_back(sound.row);
    else if (std::ranges::binary_search(now.chosen, row))
      then.chosen.push_back(sound.row);
  }
  return then;
}

auto gone(const SHEET::Worn &worn, const INK::Owner &owner) -> Flag {
  return owner.first != NONE &&
         std::ranges::binary_search(worn.lifted, owner.first) &&
         std::ranges::binary_search(worn.lifted, owner.last);
}

template <typename Mark>
void lifted(Vector<Mark> &marks, const SHEET::Worn &worn) {
  for (Mark &mark : marks)
    if (::gone(worn, mark.owner)) mark.ink = INK::LIFTED;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::worn() -> Worn {
  const Worn now = {ROLL::chosen(VIEWS::document()), ::dragged()};
  return GET::sheet().stale ? ::renamed(now) : now;
}

auto SOUND::VIEWS::ROLL::SHEET::dressed(const INK::Page &page, const Worn &worn)
  -> INK::Page {
  INK::Page now = page;
  for (INK::Glyph &glyph : now.glyphs) {
    if (glyph.row == NONE) continue;
    if (std::ranges::binary_search(worn.chosen, glyph.row))
      glyph.ink = INK::CHOSEN;
    if (std::ranges::binary_search(worn.lifted, glyph.row))
      glyph.ink = INK::LIFTED;
  }
  if (worn.lifted.empty()) return now;
  ::lifted(now.glyphs, worn);
  ::lifted(now.blocks, worn);
  ::lifted(now.lines, worn);
  return now;
}
