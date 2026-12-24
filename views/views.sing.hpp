// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "../commands.hpp"
#include "../melody.hpp"

namespace SOUND::VIEWS::SING {

void drawn(GUI::Handle page, const Score &score, const MELODY::Place &place);

auto keyed(const MELODY::Place &place) -> Key;

void chosen(GUI::Handle page, const Key &key);
auto fit(const Key &key) -> MELODY::Fit;

void listed(GUI::Handle page, Flag fresh);
auto target() -> COMMANDS::SING::Target;

}  // namespace SOUND::VIEWS::SING
