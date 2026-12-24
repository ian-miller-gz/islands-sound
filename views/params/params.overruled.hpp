// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "params.row.hpp"

namespace SOUND::VIEWS::RACK {

auto overruled(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing) -> Flag;
void overruled(SHELL::Session &session);
void scripted(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing);
void scripted(SHELL::Session &session);

}  // namespace SOUND::VIEWS::RACK

namespace SOUND::VIEWS::RACK::HELD {

auto overridden(Whole n) -> Flag;
void restore(Whole n);
auto scripted(Whole n) -> Flag;
void release(Whole n);

}  // namespace SOUND::VIEWS::RACK::HELD
