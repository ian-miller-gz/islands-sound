// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../graph.hpp"
#include "../views.hpp"
#include "../../kind.hpp"
#include "piano.places.hpp"

namespace SOUND::VIEWS::ROLL::STAFF {

namespace SIGN {
constexpr Whole SHARP = 0, FLAT = 1, NATURAL = 2, DOUBLE_SHARP = 3,
                DOUBLE_FLAT = 4;
constexpr STRING::Hot GLYPHS[] = {
  "\u266F", "\u266D", "\u266E", "\U0001D12A", "\U0001D12B"};
static_assert(SOUND::KIND::named(GLYPHS));
}  // namespace SIGN

struct Line {
  Integer place = 0;
  Whole note = 0;
  String name;
};

namespace GET {

auto lines() -> const Vector<Line> &;

auto lining() -> Whole;

auto rules() -> Vector<Integer>;

}  // namespace GET

auto placed(
  const Vector<AUDIO::PLUGIN::Voice> &voices, const Vector<Whole> &pitches)
  -> Vector<Line>;
auto gridded(const Vector<Line> &lines) -> Vector<Line>;

auto strayed(Vector<Line> lines) -> Vector<Line>;

auto relined() -> Flag;

void lined(SHELL::Session &session);

void drawn();
void ruled(const Vector<Integer> &rules);

namespace SHED {
void drawn();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL::STAFF
