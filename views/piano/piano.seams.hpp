// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../timeline.hpp"
#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL {

void seams();
void seams(SHELL::Session &session);

void ends();

namespace SEAMS {
constexpr Float MARK = 32.0f;
void built(
  GUI::Handle page, const String &bed, Whole count, Whole &stood,
  STRING::Hot kind, STRING::Hot dress);
void lined(GUI::Handle page, Whole &stood);
constexpr STRING::Hot EDGE = "edge";
constexpr STRING::Hot BED = "seam";
void bared(GUI::Handle page, const String &bed, Whole &stood);
}  // namespace SEAMS

namespace SHED {
void seams();
void ends();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL

namespace SOUND::VIEWS::ROLL::SEAMS {

struct Seam {
  Whole west = NONE, east = NONE;
  Whole at = 0;
  Flag lined = false;
};

auto lined(
  const ARRANGEMENT::TRACK::LANE::Clip &west,
  const ARRANGEMENT::TRACK::LANE::Clip &east) -> Flag;

void buttoned(
  GUI::Handle page, const String &bed, const Vector<Seam> &seams, Whole &stood);

}  // namespace SOUND::VIEWS::ROLL::SEAMS
