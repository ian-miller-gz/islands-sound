// SPDX-License-Identifier: AGPL-3.0-or-later
#include "dress.scale.hpp"

namespace {
using namespace SOUND::DRESS;

constexpr STRING::Hot SEATED = "grip", PLATE = "plate";
constexpr STRING::Hot HEADS[] = {"head"};
constexpr STRING::Hot LANES[] = {"wash"};
constexpr STRING::Hot FIELDS[] = {"stripe", "idle"};
constexpr Whole STEPS = 255;
constexpr Float FAINT = 1.02f, SURFACE = 1.4f, SLACK = 1.0005f;

auto solid(GFX::Color color, Float alpha = 1.0f) -> GFX::Color {
  color.a = alpha;
  return color;
}

struct Ground {
  GFX::Color was, now;
};

auto grounded(
  const Scale &scale, const Sheet &sheet, const Row &row,
  const Vector<GFX::Color> &worn) -> Ground {
  if (!row.style.starts_with(::SEATED) || row.style == ::SEATED)
    return {scale.was, scale.now};
  const String plate = ::PLATE + row.style.substr(String(::SEATED).size());
  const Whole seat = seated(sheet.rows, plate, FILL);
  if (seat == sheet.rows.size()) return {scale.was, scale.now};
  return {sheet.rows[seat].color, worn[seat]};
}

auto lifted(const GFX::Color &ink, const GFX::Color &ground, Float wanted)
  -> Whole {
  Whole low = 1, high = ::STEPS;
  while (low < high) {
    const Whole step = (low + high) / 2;
    const Float seen =
      COLOUR::ratio(::solid(ink, Float(step) / ::STEPS), ground);
    if (seen >= wanted)
      high = step;
    else
      low = step + 1;
  }
  return low;
}

auto eased(const Row &row, Float seen, Float wanted) -> Integer {
  if (row.style.starts_with(::SEATED) && row.key == PRESS) return -2;
  if (stemmed(row.style, ::LANES)) return 3;
  return stemmed(row.style, ::FIELDS) && seen > wanted * ::SLACK ? 1 : 0;
}

}  // namespace

auto SOUND::DRESS::veiled(
  const Scale &scale, const Sheet &sheet, const Row &row, const GFX::Color &ink,
  const Vector<GFX::Color> &worn) -> Float {
  const Flag surface = row.role == Role::NEUTRAL &&
                       COLOUR::ratio(::solid(row.color), scale.was) < ::SURFACE;
  const auto [was, now] = ::grounded(scale, sheet, row, worn);
  Float wanted = COLOUR::ratio(row.color, was);
  if (surface || wanted < ::FAINT) return row.color.a;
  if (!scale.day && stemmed(row.style, ::HEADS))
    wanted = (COLOUR::luminance(COLOUR::over(row.color, was)) + COLOUR::FLARE) /
             (COLOUR::luminance(now) + COLOUR::FLARE);
  const Whole step = ::lifted(ink, now, wanted);
  const Float seen = COLOUR::ratio(::solid(ink, Float(step) / ::STEPS), now);
  return Float(Integer(step) - ::eased(row, seen, wanted)) / ::STEPS;
}
