// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../stock.hpp"
#include "views.hpp"

namespace SOUND::VIEWS::AUTOMATE {

constexpr STRING::Hot MAKES = "menu.params.automate";
constexpr STRING::Hot SHOWS = "menu.params.automation";

auto standing(const Address &address) -> Flag;

auto offered(const Address &address) -> Flag;

void open(const Address &address);

auto said(Whole track, Whole lane) -> String;

auto titled(Whole track, Whole lane) -> String;

void pick(Whole track, Whole lane);

void picking();

}  // namespace SOUND::VIEWS::AUTOMATE
