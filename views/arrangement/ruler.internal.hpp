// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/ladder.hpp>

#include "../../constants.hpp"
#include "../../score.hpp"
#include "../../transport.hpp"
#include "../views.changes.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

constexpr Float HEADER = 4.0f;

inline const CONSTANTS::Constant CROWD{
  "arrangement.ruler.room", "Bar number spacing", 44.0f, 16.0f, 200.0f};

auto beat() -> Whole;
auto rung() -> GUI::SAC::LADDER::Rung;
auto marks() -> Vector<GUI::SAC::LADDER::Mark>;

auto spread() -> Float;

auto seated() -> Vector<GUI::SAC::LADDER::Mark>;

namespace RUNGS {
auto local() -> Float;

auto framed(Whole pulses) -> Whole;

auto ladder(const TRANSPORT::Section &one) -> Vector<GUI::SAC::LADDER::Rung>;
}  // namespace RUNGS

auto step() -> Whole;

auto runged(Whole at) -> Whole;
auto floored(Whole at) -> Whole;
auto ceiled(Whole at) -> Whole;

auto opening() -> TRANSPORT::Section;

auto bar() -> Whole;

void ruler();
void ruler(SHELL::Session &session);

auto tape() -> VIEWS::CHANGES::Tape;

auto gridded() -> Flag;

auto snapping() -> Flag;
void snap();
void snap(SHELL::Session &session);

void cap();

void cycle(
  const GUI::SAC::LADDER::Rung &step,
  const Vector<GUI::SAC::LADDER::Mark> &dressed);

void cycle(SHELL::Session &session);

}  // namespace SOUND::VIEWS::ARRANGEMENT
