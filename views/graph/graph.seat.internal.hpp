// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/nga.hpp>

#include "../views.attention.hpp"
#include "../views.glyphs.hpp"
#include "graph.internal.hpp"
#include "graph.seat.dress.hpp"

namespace SOUND::VIEWS::WIRED {

void laned(Whole index, const String &box);

void ranged(
  const Node &node, const String &box, const Vector<String> &names,
  Float letter);

auto marked() -> ATTENTION::Mark;

void cables(GUI::Handle page, const String &board);

}  // namespace SOUND::VIEWS::WIRED

namespace SOUND::VIEWS::WIRED::SEAT {

constexpr Float TALL = 44.0f;
constexpr Float LETTER = 14.0f;
constexpr Float AIR = 10.0f;
constexpr Float ORIGIN = 0.0f;
constexpr Float INSET = 3.0f;
constexpr Float HALVED = 2.0f;
constexpr STRING::Hot CARRY = "carry";
constexpr STRING::Hot LANDED = "●";
constexpr STRING::Hot SLACK = "◌";
constexpr STRING::Hot BLOCKED = "⊘";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot DORMANT = "dormant";
constexpr Float DOTTED = 2.0f;
constexpr Float FACED = 3.0f;
constexpr STRING::Hot OPENS = GLYPH::SLIDERS;
constexpr Float RAISED = 1.0f;
constexpr Whole DEVISED = 1;
constexpr Float SMALL = 12.0f;
constexpr Float KNOB = 18.0f;
constexpr Float HALF = CELL / 2.0f;
constexpr STRING::Hot PLAYING = "▶";
constexpr STRING::Hot BYPASSED = "▷";
constexpr STRING::Hot HINTED = "hint";
constexpr STRING::Hot HINT = "graph.knob.hint";
constexpr STRING::Hot LABELLED = "label";

auto banded() -> GUI::Extent;

void block(
  const String &box, STRING::Hot side, GUI::NGA::Port::Side facing, Whole port,
  const Port &worn, Float x, Whole shift, Flag muted, Flag knobbed);

void box(Whole index);

void titled(Whole index, const String &box);

void worn(Whole index, const String &box);

void knobbed(Whole index, const String &box);

void barred(Whole index, const String &box);

void build(Whole nodes, const Vector<VIEWS::WIRED::Seen> &seen, Whole before);

}  // namespace SOUND::VIEWS::WIRED::SEAT
