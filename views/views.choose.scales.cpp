// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../score.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "views.changes.hpp"
#include "views.choose.internal.hpp"

namespace {
using namespace SOUND;
namespace CHOOSE = SOUND::VIEWS::CHOOSE;
namespace CHANGES = SOUND::VIEWS::CHANGES;

constexpr STRING::Hot RESTING = "menu.scale.off";
constexpr STRING::Hot GAMUT = "menu.scale.hint", TONE = "menu.tonic.hint";

auto standing() -> Key { return TRANSPORT::keyed(CHOOSE::held().at); }

void scales() {
  const Key held = ::standing();
  Vector<String> rows, tips;
  Whole ticked = NONE;
  for (STRING::Hot scale : SCORE::scales()) {
    if (held.scale == scale) ticked = rows.size();
    rows.push_back(scale);
    tips.push_back(TEXT::get(::GAMUT));
  }
  if (ticked == NONE) ticked = rows.size();
  rows.push_back(TEXT::get(::RESTING));
  tips.push_back(VIEWS::TOOLTIPS::filled(::RESTING));
  CHOOSE::listed(CHOOSE::LISTS::SCALES, rows, tips, ticked);
}

void scaled(Whole row) {
  const Vector<STRING::Hot> names = SCORE::scales();
  if (row >= names.size()) return CHOOSE::keyed(::standing().tonic, {});
  CHOOSE::held().scale = names[row];
  CHOOSE::LISTS::TONICS.raise();
}

void tonics() {
  const String scale = CHOOSE::held().scale;
  Vector<String> rows;
  for (Whole tonic = 0; tonic < CLASSES; ++tonic)
    rows.push_back(SCORE::named({0, tonic, scale}));
  CHOOSE::listed(
    CHOOSE::LISTS::TONICS, rows, {TEXT::get(::TONE)}, ::standing().tonic);
}

void toned(Whole row) { CHOOSE::keyed(row, CHOOSE::held().scale); }

}  // namespace

const CHOOSE::List CHOOSE::LISTS::SCALES{"choose.scales", ::scales, ::scaled};
const CHOOSE::List CHOOSE::LISTS::TONICS{"choose.tonics", ::tonics, ::toned};

void SOUND::VIEWS::CHOOSE::keyed(Whole tonic, const String &scale) {
  const Whole at = held().at;
  const Key stood = TRANSPORT::keyed(at);
  const Flag same = stood.tonic == tonic && stood.scale == scale;
  if (same && CHANGES::stands(TRANSPORT::held().keys, at)) return;
  COMMANDS::keyed(at, tonic, scale);
}
