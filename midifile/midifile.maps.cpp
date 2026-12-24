// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <utility>

#include "midifile.internal.hpp"

namespace {
using namespace SOUND;

auto alike(const Tempo &one, const Tempo &other) -> Flag {
  return one.tempo == other.tempo;
}

auto alike(const Metre &one, const Metre &other) -> Flag {
  return one.numerator == other.numerator &&
         one.denominator == other.denominator;
}

auto alike(const Key &one, const Key &other) -> Flag {
  return one.tonic == other.tonic && one.scale == other.scale;
}

template <typename Row>
void ordered(Vector<Row> &rows) {
  std::ranges::stable_sort(rows, {}, &Row::at);
  Vector<Row> kept;
  for (Row &row : rows) {
    if (!kept.empty() && kept.back().at == row.at) kept.pop_back();
    if (kept.empty() || !::alike(kept.back(), row))
      kept.push_back(std::move(row));
  }
  rows = std::move(kept);
}

template <typename Row>
void begun(Vector<Row> &rows) {
  ::ordered(rows);
  if (rows.empty() || rows.front().at != 0) rows.insert(rows.begin(), Row{});
  ::ordered(rows);
}

}  // namespace

void SOUND::MIDIFILE::settled(File &file) {
  ::begun(file.tempos);
  ::begun(file.metres);
  ::ordered(file.keys);
  std::ranges::stable_sort(file.tags, {}, &Tag::at);
}
