// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "developer.internal.hpp"

namespace SOUND::VIEWS::DEVELOPER::PANEL {

void head();

void foot();

void exported();

void control();

void strings();

void numbers();

void style();

auto coloured(String &value) -> Flag;

void constants();

void changes();

void keys();

void outlines();

auto covered(const Control &control, const GUI::Entry &entry) -> Flag;

void tip();

auto typed(const String &id, String &run) -> Flag;

void write(const String &id, const String &run);

auto dragged(const String &id, const String &shown, Float &value) -> Flag;

}  // namespace SOUND::VIEWS::DEVELOPER::PANEL
