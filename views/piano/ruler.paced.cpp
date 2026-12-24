// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.ruler.hpp"
#include "sheet/sheet.hpp"

auto SOUND::VIEWS::ROLL::RULER::paced(const Band &band)
  -> Vector<GUI::SAC::LADDER::Mark> {
  const SHEET::Sheet &sheet = SHEET::GET::sheet();
  const SHEET::Row &row = sheet.rows[band.system];
  Vector<GUI::SAC::LADDER::Mark> marks;
  for (Whole at = row.first; at < row.last; ++at) {
    const SHEET::Bar &bar = sheet.bars[at];
    for (Whole into = 0; into < bar.length; into += bar.beat)
      marks.push_back({Integer(bar.at + into)});
  }
  return marks;
}
