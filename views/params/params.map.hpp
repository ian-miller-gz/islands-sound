// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../control.hpp"
#include "../views.hpp"

namespace SOUND::VIEWS::RACK {

constexpr STRING::Hot MAPPED = "params.map";

void mapped(GUI::Handle page);
void mapped(SHELL::Session &session);

void type(const Address &address);

auto assigning() -> Flag;

void map(
  GUI::Handle page, STRING::Hot list,
  const Vector<CONTROL::MAP::Binding> &rows);

void picked(
  GUI::Handle page, const String &cell, const CONTROL::MAP::Binding &binding);

auto tuned(Whole channel) -> String;

void stamp(
  GUI::Handle page, const String &row, const CONTROL::MAP::Binding &binding);

}  // namespace SOUND::VIEWS::RACK
