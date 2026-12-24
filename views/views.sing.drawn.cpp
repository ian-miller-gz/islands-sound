// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../score.hpp"
#include "views.hpp"
#include "views.sing.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MAP = "sing.map";
constexpr STRING::Hot HIGH = "sing.high", LOW = "sing.low";
constexpr STRING::Hot PLATE = "panel";
constexpr STRING::Hot INK = "found";
constexpr Float WEST = 44.0f, EAST = 6.0f, INSET = 8.0f;
constexpr Float TALLEST = 10.0f, THINNEST = 1.0f, APART = 0.5f;
constexpr Whole MOST = 1000;

VIEWS::Pool pool;

struct Frame {
  Float across = 0.0f, step = 0.0f, down = 0.0f, deep = 0.0f;
  Whole high = 0;
};

auto barred(Whole at) -> String { return std::format("sing.bar.{}", at); }

void pooled(GUI::Handle page, Whole count) {
  if (VIEWS::reborn(::pool)) ::pool = {.born = ::pool.born};
  for (Whole at = ::pool.stood; at < count; ++at) {
    const String id = ::barred(at);
    GUI::NODES::create(page, ::MAP, ::PLATE, id.c_str());
    GUI::set(page, id.c_str(), GUI::Style{::INK});
  }
  VIEWS::built(::pool, std::max(::pool.stood, count));
  VIEWS::light(::pool, ::barred, count);
}

auto framed(GUI::Handle page, Whole low, Whole high, Whole length) -> Frame {
  const GUI::Extent map = GUI::GET::extent(page, ::MAP);
  const Float rows = Float(high - low + 1);
  const Float step = (map.h - INSET * 2.0f) / rows;
  return {
    .across = (map.w - WEST - EAST) / Float(std::max(length, Whole(1))),
    .step = step,
    .down = INSET + std::max(step - TALLEST, 0.0f) / 2.0f,
    .deep = std::clamp(step - APART, THINNEST, TALLEST),
    .high = high};
}

void barred(
  GUI::Handle page, const String &id, const Note &note, const Frame &frame) {
  GUI::set(
    page, id.c_str(),
    GUI::Position{
      WEST + Float(note.at) * frame.across,
      frame.down + Float(frame.high - note.pitch) * frame.step});
  GUI::set(
    page, id.c_str(),
    GUI::Extent{
      std::max(Float(note.length) * frame.across - APART, THINNEST),
      frame.deep});
}

}  // namespace

void SOUND::VIEWS::SING::drawn(
  GUI::Handle page, const Score &score, const MELODY::Place &place) {
  const Whole count = std::min(score.notes.size(), ::MOST);
  ::pooled(page, count);
  GUI::set(page, ::HIGH, GUI::Visibility{count != 0});
  GUI::set(page, ::LOW, GUI::Visibility{count != 0});
  if (count == 0) return;
  const auto [low, high] = std::ranges::minmax(score.notes, {}, &Note::pitch);
  const Key key = keyed(place);
  GUI::set(page, ::HIGH, GUI::Text{SCORE::named(key, high.pitch)});
  GUI::set(page, ::LOW, GUI::Text{SCORE::named(key, low.pitch)});
  const Whole length = SCORE::pulsed(place.at + place.frames, place.tempos) -
                       SCORE::pulsed(place.at, place.tempos);
  const Frame frame = ::framed(page, low.pitch, high.pitch, length);
  for (Whole at = 0; at < count; ++at)
    ::barred(
      page, ::barred(at), score.notes[at * score.notes.size() / count], frame);
}
