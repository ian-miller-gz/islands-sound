// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "../text.hpp"
#include "../timeline.hpp"
#include "views.hpp"
#include "views.plates.hpp"
#include "views.sing.hpp"
#include "views.told.hpp"

namespace {
using namespace SOUND;
namespace READER = SOUND::COMMANDS::SING;
namespace PLATE = SOUND::VIEWS::SING;

constexpr STRING::Hot ASK = "sing.ask";
constexpr STRING::Hot NOTE = "sing.note";
constexpr STRING::Hot TAKE = "sing.take";
constexpr STRING::Hot CANCEL = "sing.cancel";
constexpr STRING::Hot READING = "sing.note.reading";
constexpr STRING::Hot FOUND = "sing.note.found";
constexpr STRING::Hot OFF = "sing.note.off";
constexpr STRING::Hot FLAT = "sing.note.flat", SHARP = "sing.note.sharp";
constexpr STRING::Hot ABSENT = "sing.note.none";
constexpr STRING::Hot WROTE = "told.sing.wrote";
constexpr Float CENTS = 100.0f, AUDIBLE = 15.0f;

Flag stood = false;

auto spelled(const Score &score, const Key &key) -> Vector<String> {
  const auto [low, high] = std::ranges::minmax(score.notes, {}, &Note::pitch);
  return {
    std::format("{}", score.notes.size()), SCORE::named(key, low.pitch),
    SCORE::named(key, high.pitch)};
}

auto said(const MELODY::Line *line, const Score &score, const Key &key)
  -> String {
  if (line == nullptr) return TEXT::fill(::READING, READER::done());
  if (score.notes.empty()) return TEXT::get(::ABSENT);
  Vector<String> parts = ::spelled(score, key);
  const Float cents = std::round(line->tuning * CENTS);
  if (std::abs(cents) < ::AUDIBLE) return TEXT::fill(::FOUND, parts);
  parts.push_back(std::format("{:g}", std::abs(cents)));
  parts.push_back(TEXT::get(cents < 0.0f ? ::FLAT : ::SHARP));
  return TEXT::fill(::OFF, parts);
}

auto scored(const MELODY::Line *line, const MELODY::Place &place) -> Score {
  if (line == nullptr) return {};
  return MELODY::written(*line, place, PLATE::fit(PLATE::keyed(place)));
}

auto called() -> String {
  Vector<String> names;
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    names.push_back(track.name);
  return VIEWS::unique(names, READER::named(), NONE);
}

void wrote(const MELODY::Place &place, Whole count) {
  const READER::Seat seat =
    READER::write(PLATE::target(), PLATE::fit(PLATE::keyed(place)), ::called());
  if (seat.placement == NONE) return;
  VIEWS::TOLD::say(
    TEXT::fill(::WROTE, count, TIMELINE::held().tracks[seat.track].name));
}

}  // namespace

void SOUND::VIEWS::singing() {
  const GUI::Handle page = document();
  const Flag held = READER::held();
  const Flag fresh = held && !std::exchange(::stood, held);
  if (!held) ::stood = false;
  GUI::set(page, ::ASK, GUI::Visibility{held});
  if (!held) return;
  const MELODY::Place place = READER::place();
  const MELODY::Line *line = READER::read();
  SING::chosen(page, SING::keyed(place));
  SING::listed(page, fresh);
  const Score score = ::scored(line, place);
  SING::drawn(page, score, place);
  GUI::set(page, ::NOTE, GUI::Text{::said(line, score, SING::keyed(place))});
  GUI::set(page, ::TAKE, GUI::Visibility{!score.notes.empty()});
  if (!score.notes.empty() && GUI::GET::clicked(page, ::TAKE))
    return ::wrote(place, score.notes.size());
  if (GUI::GET::clicked(page, ::CANCEL) || escaped()) READER::cancel();
}
