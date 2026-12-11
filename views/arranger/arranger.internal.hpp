// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../kind.hpp"
#include "../../score.hpp"
#include "../lane/lane.face.hpp"
#include "../views.hpp"
#include "../views.tools.hpp"
#include "arranger.face.hpp"

namespace SOUND::VIEWS::ARRANGER {

constexpr STRING::Hot NAME = "arranger";

auto region() -> Whole;

auto turned() -> Whole;

auto paged(Whole region) -> Whole;

auto turned(Whole region, Whole kind) -> Flag;

auto seen(Whole region) -> Flag;

auto facing(Whole region) -> const View &;

void stand(GUI::Handle page);

void follow();

auto turned(Whole kind) -> Flag;

auto spoken() -> STRING::Hot;

auto spoken(Whole region) -> STRING::Hot;

auto faced() -> const View *;

void label();

void door();

auto offered() -> LANE::Mark;

void keep(FIELDS::Map &face);

void restore(const FIELDS::Map &face);

void carry(Whole region, FIELDS::Map &facts);

void carried(Whole region, const FIELDS::Map &facts);

void shed();

auto faced(Whole region) -> const View *;
void ask(Whole region, const View &face);

auto own() -> Flag;
}  // namespace SOUND::VIEWS::ARRANGER
