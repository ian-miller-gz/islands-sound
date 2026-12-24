// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../control.hpp"
#include "../views.attention.hpp"
#include "../views.hpp"
#include "../rig/rig.hpp"
#include "params.row.hpp"

namespace SOUND::VIEWS::RACK {

void menu(GUI::Handle page);

void turn(
  GUI::Handle page, const String &cell, const Row &row, Standing &standing);

auto typed(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing) -> Flag;

void escape();

void moved(const Row &row, Float value);

void dial(const Row &row, Float value);
void settle();

using RIG::BOUND;
using RIG::DIALLED;
using RIG::NAMED;
using RIG::STEPPED;
constexpr STRING::Hot MARKED = "mark";
constexpr STRING::Hot HEADED = "head";

auto cut(GUI::Handle page, const Row &row, Float column) -> String;
auto fitted(GUI::Handle page, const String &cell, const Standing &standing)
  -> String;

auto centred(const AUDIO::PLUGIN::Control &published) -> Flag;

void mark(
  GUI::Handle page, const String &cell,
  const AUDIO::PLUGIN::Control &published);

void door(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing);

constexpr STRING::Hot PLATE = "params.choices";
constexpr STRING::Hot WORDS = "params.choices.rows";

void plate(GUI::Handle page, const Vector<String> &run);

void raise(GUI::Handle page, const String &cell, const Row &row);

void seated(GUI::Handle page, const String &cell, const Row &row);

auto hung(GUI::Handle page, const String &cell) -> GUI::Position;

void bound(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing);
void bound(SHELL::Session &session);

auto listen(GUI::Handle page) -> Flag;

void arm(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing);

auto words() -> Vector<SHELL::Command>;

void chooser();
void chooser(SHELL::Session &session);

auto choosing() -> Flag;

void shed();

}  // namespace SOUND::VIEWS::RACK
