// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.tools.hpp"
#include "signals.internal.hpp"

namespace SOUND::VIEWS::SIGNALS::EASEL {

auto drawing() -> Flag;

auto shape() -> Whole;

void doors();
void doors(SHELL::Session &session);

void stand(GUI::Handle page);

}  // namespace SOUND::VIEWS::SIGNALS::EASEL

namespace SOUND::VIEWS::SIGNALS::KEPT {

constexpr STRING::Hot SNAP = "signals.bench.snap";
constexpr Float BEAT = 3.0f;

auto snap() -> Float;

void sync(GUI::Handle page);

void forget();

}  // namespace SOUND::VIEWS::SIGNALS::KEPT

namespace SOUND::VIEWS::SIGNALS::PAGER {

constexpr STRING::Hot NUMBER = "lane.number";

void dial(GUI::Handle page);

}  // namespace SOUND::VIEWS::SIGNALS::PAGER
