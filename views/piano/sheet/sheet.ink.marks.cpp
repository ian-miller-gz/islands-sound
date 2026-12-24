// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "sheet.ink.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;

constexpr Float LETTER = 1.15f, ADVANCE = 0.5172f, LIFT = 0.6f, TIER = 1.75f;
constexpr Float PAD = 0.3f, CLIMB = 1.05f, DROP = 0.35f;
constexpr Float APART = 0.8f;

struct Pen {
  const INK::Hand &hand;
  Float y = 0.0f, free = 0.0f;
};

auto owns(const INK::Hand &hand, Whole pulse) -> Flag {
  const SHEET::Bar &first = hand.sheet.bars[hand.row.first];
  const SHEET::Bar &last = hand.sheet.bars[hand.row.last - 1];
  return pulse >= first.at && pulse < last.at + last.length;
}

auto stood(const INK::Hand &hand, Whole pulse) -> Float {
  if (pulse == hand.sheet.bars[hand.row.first].at) return INK::west(hand);
  return SHEET::edged(hand.row, pulse);
}

auto spelt(const String &text) -> Whole {
  constexpr unsigned char KIND = 0xC0, TAIL = 0x80;
  return Whole(std::ranges::count_if(text, [](unsigned char one) {
    return (one & KIND) != TAIL;
  }));
}

auto lettered(Pen &pen, const String &text, Float x, Whole ink) -> Float {
  const Float size = ::LETTER * ROLL::SPACE;
  const Float from = std::max(x, pen.free);
  pen.hand.page.glyphs.push_back({text, from, pen.y, size, ink});
  const Float to = from + Float(::spelt(text)) * ::ADVANCE * size;
  pen.free = to + ::APART * ROLL::SPACE;
  return to;
}

void boxed(Pen &pen, const String &text, Float x) {
  const Float pad = ::PAD * ROLL::SPACE,
              thin = INK::thin(WEIGHTS::BAR, pen.hand.size);
  const Float from = std::max(x, pen.free);
  const Float to = ::lettered(pen, text, from + pad, INK::NOTE) + pad;
  const Float top = pen.y - ::CLIMB * ROLL::SPACE;
  const Float foot = pen.y + ::DROP * ROLL::SPACE;
  Vector<INK::Block> &blocks = pen.hand.page.blocks;
  blocks.push_back({from, top, to - from, thin});
  blocks.push_back({from, foot, to - from, thin});
  blocks.push_back({from, top, thin, foot - top});
  blocks.push_back({to, top, thin, foot - top + thin});
  pen.free += pad;
}

void paced(Pen &pen, const Tempo &tempo) {
  if (!::owns(pen.hand, tempo.at)) return;
  ::lettered(
    pen, std::format("\u2669 = {:g}", std::round(tempo.tempo)),
    ::stood(pen.hand, tempo.at), INK::NOTE);
}

auto barred(const SHEET::Sheet &sheet, Whole pulse) -> Flag {
  const SHEET::Bar &bar = sheet.bars[SHEET::barring(pulse)];
  return bar.at == pulse || pulse >= bar.at + bar.length;
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::marks(const Hand &hand) {
  const Source &source = hand.sheet.source;
  const Float foot = hand.row.north + source.zone / hand.size;
  ::Pen upper = {hand, foot - ::TIER * SPACE}, lower = {hand, foot};
  if (source.bare) return ::paced(lower, source.tempos.front());
  for (const Tag &tag : source.tags)
    if (::owns(hand, tag.at)) ::boxed(upper, tag.text, ::stood(hand, tag.at));
  for (const Tempo &tempo : source.tempos) ::paced(lower, tempo);
  for (const SOUND::Span &loop : source.loops) {
    if (::owns(hand, loop.from) && !loop.text.empty())
      ::lettered(lower, loop.text, ::stood(hand, loop.from), QUIET);
    if (!::barred(hand.sheet, loop.from) || !::barred(hand.sheet, loop.to))
      looped(hand, loop, foot + ::LIFT * SPACE);
  }
}
