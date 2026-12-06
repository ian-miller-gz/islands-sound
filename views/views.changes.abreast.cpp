// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstring>
#include <tuple>

#include "../transport.hpp"
#include "views.changes.internal.hpp"

namespace {
using namespace SOUND;
namespace CHANGES = VIEWS::CHANGES;

struct Stand {
  STRING::Hot stem = "";
  Whole at = 0;
  Float down = 0.0f, place = 0.0f, wide = 0.0f;
};

template <typename Row>
void gathered(
  const CHANGES::Tape &tape, const CHANGES::Seats &seats,
  const Vector<Row> &rows, Vector<::Stand> &stands) {
  for (const Row &row : rows) {
    if (row.at == 0 && tape.head > 0.0f) continue;
    stands.push_back(
      {seats.stem, row.at, seats.down,
       tape.placed(VIEWS::framed(row.at)) + CHANGES::INSET, seats.wide});
  }
}

auto before(const ::Stand &one, const ::Stand &two) -> Flag {
  return std::tie(one.down, one.place) < std::tie(two.down, two.place);
}

}  // namespace

auto SOUND::VIEWS::CHANGES::abreast(const Tape &tape, const Laid &seats)
  -> Vector<Beside> {
  const Setting &setting = TRANSPORT::held();
  Vector<::Stand> stands;
  ::gathered(tape, seats.tempos, setting.tempos, stands);
  ::gathered(tape, seats.metres, setting.metres, stands);
  ::gathered(tape, seats.keys, setting.keys, stands);
  std::ranges::stable_sort(stands, ::before);
  Vector<Beside> band;
  const ::Stand *last = nullptr;
  Float edge = 0.0f;
  for (const ::Stand &stand : stands) {
    if (last == nullptr || last->down != stand.down) edge = stand.place;
    const Float east = std::max(stand.place, edge);
    band.push_back({stand.stem, stand.at, east - stand.place});
    edge = east + stand.wide + INSET;
    last = &stand;
  }
  return band;
}

auto SOUND::VIEWS::CHANGES::beside(
  const Vector<Beside> &band, STRING::Hot stem, Whole at) -> Float {
  for (const Beside &one : band)
    if (one.at == at && std::strcmp(one.stem, stem) == 0) return one.east;
  return 0.0f;
}
