// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "arrangement.internal.hpp"
#include "choice.internal.hpp"

auto SOUND::VIEWS::ARRANGEMENT::chosen() -> Vector<Whole> {
  const String board = VIEWS::ARRANGEMENT::board();
  const Whole count = boxes().size();
  Vector<Whole> rows;
  for (const STRING::Cold &id :
       GUI::NGA::GET::selections(VIEWS::document(), board.c_str())) {
    const Whole row = GUI::SAC::SEAT::row(String(id), board.c_str());
    if (row < count && std::find(rows.begin(), rows.end(), row) == rows.end())
      rows.push_back(row);
  }
  std::sort(rows.begin(), rows.end());
  return rows;
}

void SOUND::VIEWS::ARRANGEMENT::chosen(const Vector<Whole> &rows) {
  choosing(rows);
  const GUI::Handle page = VIEWS::document();
  const String board = VIEWS::ARRANGEMENT::board();
  for (Whole row = 0; row < boxes().size(); ++row)
    GUI::NGA::set(
      page, GUI::SAC::SEAT::named(board.c_str(), row).c_str(),
      GUI::NGA::Selected{
        std::find(rows.begin(), rows.end(), row) != rows.end()});
}

auto SOUND::VIEWS::ARRANGEMENT::mates(Whole row) -> Vector<Whole> {
  const Vector<Whole> rows = chosen();
  const Vector<Box> &laid = boxes();
  if (row >= laid.size()) return {};
  if (std::find(rows.begin(), rows.end(), row) == rows.end()) return {row};
  return rows;
}
