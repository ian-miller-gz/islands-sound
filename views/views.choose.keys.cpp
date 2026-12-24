// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../score.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "views.choose.internal.hpp"

namespace {
using namespace SOUND;
namespace CHOOSE = SOUND::VIEWS::CHOOSE;

constexpr STRING::Hot SHARP = "choose.sharp", SHARPS = "choose.sharps";
constexpr STRING::Hot FLAT = "choose.flat", FLATS = "choose.flats";
constexpr STRING::Hot OTHER = "menu.key.other";
constexpr STRING::Hot HINT = "menu.marks.key-here.hint";
constexpr Integer FIFTH = 7;
constexpr STRING::Hot ROW = "{:<10}{:<9}";

constexpr Integer SIGNS[] = {0, 1, 2, 3, 4, 5, 6, -1, -2, -3, -4, -5};

struct Kind {
  STRING::Hot scale = "";
  Integer plain = 0;
};

constexpr Kind KINDS[] = {{"major", 0}, {"minor", 9}};

auto keys() -> Vector<Key> {
  constexpr Integer ROUND = Integer(CLASSES);
  Vector<Key> rows;
  for (const Kind &kind : ::KINDS)
    for (const Integer signs : ::SIGNS) {
      const Integer tonic = (kind.plain + signs * ::FIFTH) % ROUND;
      rows.push_back({0, Whole((tonic + ROUND) % ROUND), kind.scale});
    }
  return rows;
}

auto counted(Integer signs) -> String {
  const Whole count = Whole(std::abs(signs));
  if (count == 0) return {};
  if (count == 1) return TEXT::get(signs < 0 ? ::FLAT : ::SHARP);
  return TEXT::fill(signs < 0 ? ::FLATS : ::SHARPS, std::to_string(count));
}

auto ticked(const Vector<Key> &rows) -> Whole {
  const Key held = TRANSPORT::keyed(CHOOSE::held().at);
  if (SCORE::degree(held, held.tonic) == NONE) return NONE;
  for (Whole row = 0; row < rows.size(); ++row)
    if (rows[row].tonic == held.tonic && rows[row].scale == held.scale)
      return row;
  return rows.size();
}

void raise() {
  const Vector<Key> rows = ::keys();
  Vector<String> labels;
  for (Whole row = 0; row < rows.size(); ++row)
    labels.push_back(
      std::format(
        ::ROW, SCORE::named(rows[row]),
        ::counted(::SIGNS[row % std::size(::SIGNS)])));
  labels.push_back(TEXT::get(::OTHER));
  Vector<String> tips(rows.size(), TEXT::get(::HINT));
  tips.push_back(VIEWS::TOOLTIPS::filled(::OTHER));
  CHOOSE::listed(CHOOSE::LISTS::KEYS, labels, tips, ::ticked(rows));
}

void took(Whole row) {
  const Vector<Key> rows = ::keys();
  if (row >= rows.size()) return CHOOSE::LISTS::SCALES.raise();
  CHOOSE::keyed(rows[row].tonic, rows[row].scale);
}

}  // namespace

const CHOOSE::List CHOOSE::LISTS::KEYS{"choose.keys", ::raise, ::took};
