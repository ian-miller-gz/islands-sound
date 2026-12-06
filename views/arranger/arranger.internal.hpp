// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include "../../kind.hpp"
#include "../../score.hpp"
#include "../lane/lane.face.hpp"
#include "../views.hpp"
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

auto doubled() -> Flag;

auto turned(Whole kind) -> Flag;

auto spoken() -> STRING::Hot;

auto spoken(Whole region) -> STRING::Hot;

auto faced() -> const View *;

void label(GUI::Handle page);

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

namespace SOUND::VIEWS::ARRANGER::TOOLS {

constexpr STRING::Hot HANDLE = "arranger.handle";

constexpr Whole SEATS = 4;

auto seated(Whole region, Flag session) -> Whole;

auto docked(GUI::Handle page) -> GUI::Position;

void fit(GUI::Handle page, Flag session);

void beside(GUI::Handle page, Flag session, GUI::Position stands);

void seat(GUI::Handle page);

auto roomed(GUI::Handle page, Whole region, GUI::Position wanted)
  -> GUI::Position;

void restore(std::span<const GUI::Position> kept, Flag docks);

void state(SHELL::Session &session);

}  // namespace SOUND::VIEWS::ARRANGER::TOOLS

namespace SOUND::VIEWS::ARRANGER::TOOLS::GET {

auto places() -> std::span<const GUI::Position>;

}  // namespace SOUND::VIEWS::ARRANGER::TOOLS::GET
