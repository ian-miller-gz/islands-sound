// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../views.split.regions.hpp"
#include "sheet.gamut.hpp"
#include "sheet.page.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Chord;

constexpr STRING::Hot HEAD = "sheet rows {} bars {} staves {} stale {}";
constexpr STRING::Hot ROW = "row {} bars {} {}";
constexpr STRING::Hot SMALL = " size {:.3f}";
constexpr STRING::Hot MARK = "bar {} staff {} voice {} at {} value {}{}{} {}{}";
constexpr STRING::Hot SIGNED = "signature bar {} fifths {}";
constexpr STRING::Hot TURNED = "signature bar {} at {} fifths {}";
constexpr STRING::Hot OFF = "sheet off";
constexpr STRING::Hot DOTS[] = {"", ".", ".."};

auto pitched(const Chord &chord) -> String {
  String said;
  for (const SHEET::Head &head : chord.heads) {
    said += (said.empty() ? "" : "+") + std::to_string(head.pitch);
    if (head.sign != NONE) said += "!";
    if (head.tied) said += "~";
  }
  return chord.rest ? "rest" : said;
}

auto hung(const Chord &chord) -> String {
  if (chord.rest) return {};
  const STRING::Hot way = chord.down ? " down" : " up";
  if (chord.group == NONE) return way;
  return std::format("{} beam {}", way, chord.group);
}

void row(SHELL::Session &session, const SHEET::Sheet &sheet, Whole at) {
  const SHEET::Row &one = sheet.rows[at];
  const String small =
    one.size < 1.0f ? std::format(::SMALL, one.size) : String();
  session.print(
    std::format(
      ::ROW, at, sheet.bars[one.first].number,
      sheet.bars[one.last - 1].number) +
    small);
}

void bar(SHELL::Session &session, const SHEET::Sheet &sheet, Whole at) {
  const SHEET::Bar &one = sheet.bars[at];
  if (at == 0 || one.keyed)
    session.print(
      std::format(::SIGNED, one.number, SHEET::gamut(one.key).fifths));
  for (const SHEET::Turn &turn : one.turns)
    session.print(
      std::format(
        ::TURNED, one.number, turn.at, SHEET::gamut(turn.key).fifths));
  for (const Chord &chord : sheet.measures[at].chords)
    session.print(
      std::format(
        ::MARK, sheet.bars[at].number, chord.staff, chord.voice, chord.piece.at,
        chord.piece.base, ::DOTS[chord.piece.dots],
        chord.piece.three ? "t" : "", ::pitched(chord), ::hung(chord)));
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::sheet(SHELL::Session &session) {
  const SPLIT::Turn turn(SPLIT::turned());
  if (!papered()) return session.print(::OFF);
  const Sheet &sheet = GET::sheet();
  session.print(
    std::format(
      ::HEAD, sheet.rows.size(), sheet.bars.size(), sheet.staves.size(),
      Whole(sheet.stale)));
  for (Whole row = 0; row < sheet.rows.size(); ++row)
    ::row(session, sheet, row);
  for (Whole at = 0; at < sheet.bars.size(); ++at)
    if (!sheet.bars[at].spare) ::bar(session, sheet, at);
}
