// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../text.hpp"
#include "../views.hpp"

namespace SOUND::VIEWS::TRACKS {

constexpr STRING::Hot NAME = "tracks";
constexpr STRING::Hot ROWS = "tracks.rows";
constexpr STRING::Hot SHEET = "tracks.edit";
constexpr STRING::Hot FIELD = "tracks.edit.name";

void edit(Whole track);

void menu(GUI::Handle page);

auto unique(const String &name, Whole self) -> String;

auto master(Whole track) -> Flag;

void shed(Whole track);

struct Hushed {
  String mute, solo;
};

void hush(GUI::Handle page, const Hushed &doors, Whole track, Whole lane);

void ordering(GUI::Handle page);

auto ordering() -> String;

void made(GUI::Handle page);

void make(GUI::Handle page);
auto making() -> Flag;
void steadied(GUI::Handle page);
void settled();
void settled(const String &root);

void editing();
void editing(SHELL::Session &session);

void raised(GUI::Handle page);

void lowered(GUI::Handle page);

auto swatched() -> Whole;

void mark(Whole held);

}  // namespace SOUND::VIEWS::TRACKS
