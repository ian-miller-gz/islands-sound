// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.quantised.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

constexpr Whole EARLY = 48, LOOSE = 60, STRICT = 24, THIRDS = 48;
constexpr Whole HALVES = 2, THREE = 3, QUARTERS = 4, NEVER = 0;

struct Cell {
  Whole at = 0, wide = 0, step = 0;
  Flag compound = false, swung = false, three = false;
};

using Range = std::span<SHEET::Tone>;

auto offset(const SHEET::Tone &tone, const Cell &cell) -> Whole {
  return tone.sound.at > cell.at ? tone.sound.at - cell.at : 0;
}

auto nearest(Whole into, Whole step) -> Whole {
  return (into + step / ::HALVES) / step;
}

auto astray(Range tones, const Cell &cell, Whole step) -> Whole {
  Whole most = 0;
  for (const SHEET::Tone &tone : tones) {
    const Whole into = ::offset(tone, cell);
    const Whole line = ::nearest(into, step) * step;
    most = std::max(most, into > line ? into - line : line - into);
  }
  return most;
}

void thirds(Range tones, Cell &cell) {
  const Whole step = cell.wide / ::THREE;
  cell.three = std::ranges::any_of(tones, [&](const SHEET::Tone &tone) {
    return ::nearest(::offset(tone, cell), step) == 1;
  });
  cell.swung = !cell.three;
  cell.step = step;
}

void stepped(Range tones, Cell &cell) {
  const Whole parts[] = {
    1, cell.compound ? ::THREE : ::HALVES,
    cell.compound ? ::THREE * ::HALVES : ::QUARTERS};
  for (const Whole part : parts) {
    cell.step = cell.wide / part;
    if (::astray(tones, cell, cell.step) <= ::LOOSE) return;
  }
  const Flag third =
    !cell.compound && ::astray(tones, cell, cell.wide / ::THREE) <= ::THIRDS;
  if (third) return ::thirds(tones, cell);
  const Whole fine = cell.step / ::HALVES;
  if (cell.wide >= PULSES && ::astray(tones, cell, fine) <= ::STRICT)
    cell.step = fine;
}

auto fallen(const SHEET::Tone &tone, const Cell &cell) -> Whole {
  const Whole line = ::nearest(::offset(tone, cell), cell.step);
  if (!cell.swung) return cell.at + line * cell.step;
  return cell.at + (line >= ::HALVES ? cell.wide / ::HALVES : ::NEVER) +
         (line >= ::THREE ? cell.wide / ::HALVES : ::NEVER);
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::placed(
  std::span<Tone> tones, const Bar &bar, Whole staff, Vector<Triplet> &triplets)
  -> Whole {
  Whole next = 0;
  const Flag threes = compound(bar.numerator, bar.denominator);
  const Whole close = bar.at + bar.length;
  const Whole wide = threes ? bar.beat : std::min(bar.beat, PULSES);
  for (Whole at = bar.at; at < close; at += wide) {
    const Whole ends = std::min(at + wide, close), first = next;
    while (next < tones.size() && tones[next].sound.at + ::EARLY < ends) ++next;
    if (first == next) continue;
    Cell cell = {at, wide, 0, threes};
    const Range held = tones.subspan(first, next - first);
    ::stepped(held, cell);
    for (Tone &tone : held) tone.from = tone.to = ::fallen(tone, cell);
    if (cell.three) triplets.push_back({staff, at, ends});
  }
  return next;
}
