// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../../constants.hpp"
#include "../../score.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

constexpr Float INLAY = 4.0f;

inline const CONSTANTS::Constant CABLE{
  "arrangement.lane.empty", "Empty lane height", 22.0f, 12.0f, 80.0f};
inline const CONSTANTS::Constant SHUT{
  "arrangement.lane.closed", "Closed clip lane height", 56.0f, 24.0f, 160.0f};
inline const CONSTANTS::Constant OPEN{
  "arrangement.lane.open", "Open clip lane height", 96.0f, 40.0f, 320.0f};
constexpr Float GAP = 6.0f;
constexpr Float CURB = 3.0f;

constexpr Float SHELF = 44.0f;

auto rail(Whole band) -> Float;

auto depth(Whole band) -> Float;

auto inlay(Whole band) -> Float;
auto inlaid(Whole band) -> Float;

auto banded(Whole track, Whole lane) -> Whole;

auto plated(Whole kind) -> String;

auto shelf(Whole band) -> Float;

auto shelved(Float down) -> Flag;

void cover();
void cover(SHELL::Session &session);

void bands();
void bands(SHELL::Session &session);

struct Ribbon {
  Float top = 0.0f, bottom = 0.0f;
  String name;
  Whole track = 0;
};

auto ribbons() -> Vector<Ribbon>;
void names();
void names(SHELL::Session &session);

auto ribboned(Float down) -> Whole;

void reveal(Whole track);
void revealed();

struct Row {
  Whole track = NONE, lane = 0, band = 0;
};
auto row(Float down) -> Row;

auto seated(Whole band) -> Row;

void hint();

auto sketched(Whole band) -> Flag;

}  // namespace SOUND::VIEWS::ARRANGEMENT
