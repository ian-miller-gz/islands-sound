// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../lane/lane.face.hpp"
#include "../../kind.hpp"
#include "piano.modes.hpp"

namespace SOUND::VIEWS::ROLL {

constexpr STRING::Hot NOTATIONS[] = {"tonal", "percussion"};
static_assert(SOUND::KIND::named(NOTATIONS));

constexpr STRING::Hot PRESENTATIONS[] = {"grid", "staff"};
static_assert(SOUND::KIND::named(PRESENTATIONS));
constexpr STRING::Hot ABSENT = "none";

namespace SHOWN {

constexpr STRING::Hot NOTATIONS[] = {
  "menu.notation.tonal", "menu.notation.percussion"};
constexpr STRING::Hot PRESENTATIONS[] = {
  "menu.presentation.grid", "menu.presentation.staff"};

}  // namespace SHOWN

constexpr STRING::Hot TONIC = "piano.bench.tonic";
constexpr STRING::Hot SCALE = "piano.bench.scale";
constexpr STRING::Hot MAP = "piano.bench.map";

namespace GET {

auto mapped() -> Vector<String>;

auto instruments() -> Vector<String>;

auto voices() -> Vector<AUDIO::PLUGIN::Voice>;

auto railed() -> Vector<Whole>;

}  // namespace GET

auto faced() -> LANE::Face &;

auto most() -> GUI::Extent;

void notate();
void notate(SHELL::Session &session);

void present();
void present(SHELL::Session &session);

void map();

}  // namespace SOUND::VIEWS::ROLL
