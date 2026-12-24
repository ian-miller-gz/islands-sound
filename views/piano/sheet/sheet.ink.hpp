// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../piano.weights.hpp"
#include "sheet.ink.types.hpp"

namespace SOUND::VIEWS::ROLL::SHEET::INK {

auto thin(Float spaces, Float size) -> Float;

constexpr Cut PLAINLY = {0.1985f, 0.134f};

auto set(STRING::Hot text, const Cut &cut, Float x, Float y, Whole ink)
  -> Glyph;

struct Hand {
  const Sheet &sheet;
  const Row &row;
  Page &page;
  Float size = 1.0f;
};

auto own(const Row &row) -> Row;

void sized(Page &page, Float size);

auto down(const Row &row, Integer seat) -> Float;

auto bent(const Measure &measure, const Chord &chord, const Head &head)
  -> Float;

auto tipped(const Row &row, const Chord &chord) -> Float;

auto middle(const Measure &measure, const Chord &chord) -> Float;

auto middle(const Measure &measure, const Chord &chord, const Head &head)
  -> Float;

auto stemmed(const Measure &measure, const Chord &chord) -> Float;

auto worn(const Chord &chord) -> Whole;

auto owned(const Chord &chord) -> Owner;

void numbers(const Hand &hand);

void staves(const Hand &hand);
void heads(const Hand &hand, Whole bar);
void strokes(const Hand &hand, Whole bar);
void rests(const Hand &hand, Whole bar);
void stems(const Hand &hand, Whole bar);
void beams(const Hand &hand, Whole bar);
void flags(const Hand &hand, Whole bar);
void ties(const Hand &hand, Whole bar);
void triplets(const Hand &hand, Whole bar);
void bars(const Hand &hand);
void clefs(const Hand &hand);
void signs(const Hand &hand);
void marks(const Hand &hand);

void looped(const Hand &hand, const SOUND::Span &loop, Float y);

auto west(const Hand &hand) -> Float;
auto east(const Hand &hand) -> Float;

void ledgers(
  const Hand &hand, Whole staff, Integer seat, Float middle, Whole ink,
  Owner owner = {});

auto drawn(const Sheet &sheet, Whole row) -> Page;

}  // namespace SOUND::VIEWS::ROLL::SHEET::INK
