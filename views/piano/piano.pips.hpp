// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../lane/lane.mark.hpp"
#include "piano.notes.hpp"
#include "piano.spaces.hpp"

namespace SOUND::VIEWS::ROLL {

constexpr Whole TIERS = 4;
constexpr Float GHOST = 0.75f;

auto tier(const Pip &pip) -> Whole;
auto tinted(STRING::Hot stem, Whole tier) -> String;
void tinted(SHELL::Session &session);

struct Seated {
  Whole turn = NONE, ground = NONE;
  Vector<Pip> pips;
};

auto stirred(Seated &held, const Vector<Pip> &drawn, Flag again)
  -> Vector<Whole>;

void dressed(
  GUI::Handle page, const Vector<Pip> &wanted, const Vector<Pip> &shown,
  const Vector<Whole> &rows);

struct Box {
  GUI::Position at;
  GUI::Extent size;
  auto operator==(const Box &) const -> Bool = default;
};
auto boxed(const Pip &pip) -> Box;
auto shaded(const Pip &pip) -> Box;

void gathered(const LANE::Clip &span, Whole track, Vector<Pip> &wanted);

void echoed(const LANE::Clip &span, Whole track, Vector<Pip> &found);

auto inside(const Vector<Pip> &pips) -> Vector<Pip>;

auto ghosts() -> Vector<Pip>;
void ghosts(GUI::Handle page);
void ghosts(SHELL::Session &session);

auto repeated() -> const Vector<Pip> &;
auto repeats() -> Vector<Pip>;
void repeats(GUI::Handle page);
void repeats(SHELL::Session &session);

void shadows(GUI::Handle page);

namespace HEADS {

constexpr Whole RESTING = 0, CHOSEN = 1, AFLOAT = 2;

constexpr Whole SOFT = 0, EVEN = 1, LOUD = 2;

struct Worn {
  Whole pitch = NONE, ink = NONE, notation = NONE, tier = NONE, loud = NONE;
  Integer place = 0;
  auto operator==(const Worn &) const -> Bool = default;
};

struct Child {
  STRING::Hot name, kind;
  GUI::Position at;
  GUI::Extent size;
  Float letter = 0.0f;
};
extern const Child HEAD, MARK, ACCENT, GHOST;

auto named(Whole row, const Child &child) -> String;

void stand(GUI::Handle page, Whole row);
void drop(GUI::Handle page, Whole row);
void dress(GUI::Handle page, Whole row, const Worn &now);

auto banded(const Pip &pip) -> Whole;
void stressed(GUI::Handle page, Whole row, const Worn &now);

void seat(
  GUI::Handle page, const Vector<Pip> &wanted, const Vector<Whole> &rows);

}  // namespace HEADS

namespace SHED {
void heads();
void ghosts();
void repeats();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL
