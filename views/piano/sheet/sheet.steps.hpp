// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

auto barred(const Source &source) -> Vector<Bar>;

auto staved(const Source &source) -> Vector<Stave>;

struct Stand {
  Whole staff = 0;
  Integer seat = 0;
};
auto stood(
  const Vector<Stave> &staves, const Key &key, Whole pitch, Whole split)
  -> Stand;

constexpr Whole SPLIT = 60;

void handed(
  Vector<Bar> &bars, const Source &source, const Vector<Stave> &staves);

auto quantised(
  const Source &source, const Vector<Bar> &bars, const Vector<Stave> &staves)
  -> Take;

auto pieces(
  const Bar &bar, Whole from, Whole to, Flag rest,
  const Vector<Triplet> &triplets) -> Vector<Piece>;

auto filled(const Take &take, const Vector<Bar> &bars, Whole staves, Flag drums)
  -> Vector<Measure>;

void altered(Measure &measure, const Bar &bar);

void beamed(Measure &measure, const Bar &bar);

void stemmed(Measure &measure, const Vector<Stave> &staves, Flag drums);

void crowded(Measure &measure);

void bent(Measure &measure, const Vector<Stave> &staves);

void settled(Measure &measure, const Vector<Stave> &staves);

void columned(Measure &measure, const Bar &bar, Flag drums);

auto sprung(Whole pulses) -> Float;

void rowed(Sheet &sheet);

void tipped(Measure &measure, const Vector<Stave> &staves);

void seated(Sheet &sheet);

void stacked(Sheet &sheet);

auto headed(const Sheet &sheet, Whole bar, Float size) -> Float;

auto changed(const Sheet &sheet, Whole bar) -> Float;
auto cleared(const Sheet &sheet, Whole bar) -> Float;

auto stamped(const Bar &bar) -> Float;

auto aired(const Bar &bar) -> Float;

auto sourced() -> Source;
auto gathered() -> Vector<Sound>;

auto roomed(const Source &one, const Source &two) -> Flag;
auto same(const Source &one, const Source &two) -> Flag;

auto engraved(Source source) -> Sheet;

}  // namespace SOUND::VIEWS::ROLL::SHEET
