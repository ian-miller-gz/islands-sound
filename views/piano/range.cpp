// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../views.flags.hpp"
#include "piano.internal.hpp"
#include "piano.paper.hpp"
#include "piano.spans.hpp"
#include "piano.washes.hpp"

namespace {
using namespace SOUND;
using VIEWS::ROLL::Span;

constexpr STRING::Hot GROUND = "range";
constexpr STRING::Hot LETTERED = "name";
constexpr STRING::Hot INKED = "rangename";
constexpr Float LETTER = 14.0f;
constexpr Float INSET = 5.0f;
constexpr Float PAD = 3.0f;
auto under() -> Float { return VIEWS::HOIST + PAD; }
constexpr Float NAMED = 180.0f;

VIEWS::Sided<Whole> stood;
VIEWS::Sided<Whole> born;

auto ground() -> String { return VIEWS::ROLL::board() + "." + ::GROUND; }

auto held(const Span &span) -> Float {
  const GUI::Handle page = VIEWS::document();
  const String board = VIEWS::ROLL::board();
  const Float pan = GUI::NGA::GET::pan(page, board.c_str()).x;
  const Float zoom = GUI::NGA::GET::zoom(page, board.c_str()).value;
  const VIEWS::ROLL::SYSTEMS::Piece piece =
    VIEWS::ROLL::SYSTEMS::cut(span.opens, span.closes).front();
  const Float opens = (piece.from - pan) * zoom;
  const Float wide = (piece.to - piece.from) * zoom;
  const Float room = std::max(::INSET, wide - ::NAMED - ::INSET);
  return std::clamp(VIEWS::ROLL::margin() + ::INSET - opens, ::INSET, room);
}

void build(GUI::Handle page, Whole count) {
  const String bed = ::ground();
  if (count != 0 && !GUI::GET::visibility(page, bed.c_str()))
    BOARDS::place(page, VIEWS::ROLL::board().c_str(), "panel", bed, {}, {});
  BOARDS::sweep(page, bed.c_str(), count, ::stood());
  for (Whole span = ::stood(); span < count; ++span) {
    const String id = GUI::SAC::SEAT::named(bed.c_str(), span);
    BOARDS::place(page, bed.c_str(), "panel", id, {}, {});
    GUI::set(page, id.c_str(), GUI::Style{::GROUND});
    GUI::set(page, id.c_str(), GUI::Depth{VIEWS::ROLL::LIT});
    const String name = id + "." + ::LETTERED;
    BOARDS::place(
      page, id.c_str(), "label", name, {::INSET, ::under()},
      {::NAMED, ::LETTER});
    GUI::set(page, name.c_str(), GUI::Style{::INKED});
    GUI::set(page, name.c_str(), GUI::Size{::LETTER});
    GUI::set(page, name.c_str(), GUI::Depth{VIEWS::ROLL::CREST});
    GUI::NGA::set(
      page, name.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  }
  ::stood() = count;
}

}  // namespace

void SOUND::VIEWS::ROLL::SHED::range() {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::born())) ::stood() = 0;
  if (::stood() == 0) return;
  ::build(page, 0);
  BOARDS::drop(page, ::ground());
}

void SOUND::VIEWS::ROLL::range() {
  if (papered() && !MODE::editing()) return SHED::range();
  const GUI::Handle page = document();
  const Vector<Span> lit = spans();
  if (VIEWS::reborn(::born())) ::stood() = 0;
  if (lit.size() != ::stood()) ::build(page, lit.size());
  const String bed = ::ground();
  const Float under = papered() ? ::under() / scaled() : ::under();
  for (Whole span = 0; span < lit.size(); ++span) {
    const String id = GUI::SAC::SEAT::named(bed.c_str(), span);
    const Vector<SYSTEMS::Piece> pieces =
      SYSTEMS::cut(lit[span].opens, lit[span].closes);
    const SYSTEMS::Piece &piece = pieces.front();
    GUI::set(page, id.c_str(), GUI::Position{piece.from, piece.top});
    GUI::set(page, id.c_str(), GUI::Extent{piece.to - piece.from, piece.deep});
    SYSTEMS::hung(page, id, pieces, {::GROUND});
    const String name = id + "." + ::LETTERED;
    GUI::set(page, name.c_str(), GUI::Text{lit[span].name});
    GUI::set(page, name.c_str(), GUI::Position{::held(lit[span]), under});
  }
  PAPER::range({bed, lit.size(), ::GROUND});
}
