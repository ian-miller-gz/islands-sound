// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <iterator>
#include <string_view>

#include "../lane/lane.face.hpp"
#include "../../kind.hpp"
#include "piano.modes.hpp"

namespace SOUND::VIEWS::ROLL {

constexpr STRING::Hot NOTATIONS[] = {"tonal", "percussion"};
static_assert(SOUND::KIND::named(NOTATIONS));

constexpr STRING::Hot PRESENTATIONS[] = {"grid", "staff"};
static_assert(SOUND::KIND::named(PRESENTATIONS));
constexpr STRING::Hot ABSENT = "none";

struct Drawing {
  STRING::Hot name = "";
  Whole notation = TONAL;
  Whole presentation = PRESENTATION::GRID;
};

constexpr Drawing DRAWINGS[] = {
  {"grid", TONAL, PRESENTATION::GRID},
  {"staff", TONAL, PRESENTATION::STAFF},
  {"percussion", PERCUSSION, PRESENTATION::GRID},
  {"kit", PERCUSSION, PRESENTATION::STAFF}};
static_assert(std::ranges::none_of(DRAWINGS, [](const Drawing &one) {
  return !one.name || !*one.name;
}));

constexpr Whole RESTING = 0;

constexpr auto clamp(Whole drawing) -> Whole {
  return drawing < std::size(DRAWINGS) ? drawing : RESTING;
}

constexpr auto find(std::string_view name) -> Whole {
  for (Whole at = 0; at < std::size(DRAWINGS); ++at)
    if (DRAWINGS[at].name == name) return at;
  return NONE;
}

constexpr auto find(Whole notation, Whole presentation) -> Whole {
  for (Whole at = 0; at < std::size(DRAWINGS); ++at)
    if (
      DRAWINGS[at].notation == notation &&
      DRAWINGS[at].presentation == presentation)
      return at;
  return NONE;
}

namespace SHOWN {

constexpr STRING::Hot DRAWINGS[] = {
  "menu.notation.grid", "menu.notation.staff", "menu.notation.percussion",
  "menu.notation.kit"};
static_assert(std::size(DRAWINGS) <= std::size(ROLL::DRAWINGS));

}  // namespace SHOWN

constexpr STRING::Hot TONIC = "piano.bench.tonic";
constexpr STRING::Hot SCALE = "piano.bench.scale";
constexpr STRING::Hot MAP = "piano.bench.map";
constexpr STRING::Hot MAPPED = "piano.bench.mapped";

namespace GET {

auto mapped() -> Vector<String>;

auto instruments() -> Vector<String>;

auto voices() -> Vector<AUDIO::PLUGIN::Voice>;

auto railed() -> Vector<Whole>;

}  // namespace GET

auto faced() -> LANE::Face &;
auto seen() -> const LANE::Face &;

auto most() -> GUI::Extent;

void notate();
void notate(SHELL::Session &session);

void present(SHELL::Session &session);

void draw(SHELL::Session &session);

void map();

}  // namespace SOUND::VIEWS::ROLL
