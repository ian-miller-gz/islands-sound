// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "wave.rows.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;
namespace RIG = SOUND::VIEWS::RIG;

void door(GUI::Handle page, Whole row, Whole at, const RIG::Source &source) {
  const String cell = std::format("{}.{}", WAVE::ROWS, row);
  const Whole taken = VIEWS::MENU::taken(cell.c_str());
  if (taken != NONE) source.write(Float(taken));
  if (!GUI::GET::visibility(page, cell.c_str())) return;
  const String door = cell + "." + RIG::STEPPED;
  GUI::set(page, door.c_str(), GUI::Visibility{true});
  if (!RIG::asked(page, cell)) return;
  VIEWS::MENU::raise(source.published().labels, cell.c_str(), door.c_str());
  VIEWS::MENU::tips(WAVE::DETAIL::hinted(at));
}

}  // namespace

void SOUND::VIEWS::WAVE::DETAIL::doors(GUI::Handle page, Whole first) {
  const Vector<RIG::Source> rows = sources();
  for (Whole row = 0; row < rows.size(); ++row)
    ::door(page, first + row, row, rows[row]);
}
