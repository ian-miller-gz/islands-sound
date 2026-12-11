// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "views.hotkeys.hpp"

namespace {
using namespace SOUND;
using VIEWS::HOTKEYS::Row;

struct Reserved {
  Whole letter = 0;
  STRING::Hot act = "";
};

constexpr Reserved RESERVED[] = {
  {'D', "draw"}, {'S', "select"}, {'P', "split"}};

auto plain(const VIEWS::Chord &chord) -> Flag {
  return chord.action == INPUT::KEYS::TEXT && !chord.control && !chord.shift;
}

auto taken(const Row &row) -> Flag {
  if (!::plain(row.chord)) return false;
  for (const Reserved &reserved : ::RESERVED)
    if (reserved.letter == row.chord.code)
      return std::string_view(reserved.act) != row.act;
  return false;
}

auto doubled(const Vector<Row> &rows, Whole at) -> Flag {
  for (Whole before = 0; before < at; ++before)
    if (
      std::string_view(rows[before].family) == rows[at].family &&
      rows[before].chord == rows[at].chord)
      return true;
  return false;
}

}  // namespace

auto SOUND::VIEWS::HOTKEYS::clashes() -> Vector<Row> {
  const Vector<Row> rows = listed();
  Vector<Row> found;
  for (Whole at = 0; at < rows.size(); ++at)
    if (::taken(rows[at]) || ::doubled(rows, at)) found.push_back(rows[at]);
  return found;
}
