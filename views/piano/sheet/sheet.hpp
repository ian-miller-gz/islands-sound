// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.chords.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

namespace CLEF {
constexpr Whole TREBLE = 0, BASS = 1, DRUMS = 2;
}  // namespace CLEF

constexpr Integer CEILING = -30, FLOOR = 60;

constexpr Integer AIR = 4, SPAN = 8, APART = 8;

constexpr Whole STEMLESS = 4 * PULSES;

constexpr Whole RANKS = 3;

constexpr Integer MIDDLE = 10, BASS = 12;

auto sounded(const Vector<Stave> &staves, const Key &key, Integer seat)
  -> Whole;

void engrave();

namespace GET {
auto sheet() -> const Sheet &;

auto seat(Whole row) -> const Seat *;
}  // namespace GET

namespace LADDER {
auto lane(Whole pitch, Whole at) -> Float;
auto pitch(Float y, Whole at) -> Whole;
auto deep() -> Float;
}  // namespace LADDER

auto struck(Integer seat, Whole at) -> Whole;

auto along(const Row &row, Whole pulse) -> Float;

auto edged(const Row &row, Whole pulse) -> Float;

auto bounded(const Row &row, Float x) -> Whole;

auto timed(const Row &row, Float x) -> Whole;

auto barring(Whole pulse) -> Whole;

}  // namespace SOUND::VIEWS::ROLL::SHEET
