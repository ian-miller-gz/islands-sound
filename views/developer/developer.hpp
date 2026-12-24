// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>
#include <island/gui/gui.hpp>
#include <island/input.hpp>
#include <shell.hpp>

namespace SOUND::VIEWS::DEVELOPER {

void open(STRING::Hot assets);

void close();

auto standing() -> Flag;

void stand(Flag on);

auto hold() -> Flag;

auto handed() -> Flag;

auto panel() -> GUI::Handle;

auto unclaimed() -> INPUT::KEYS::Event;

void frame();

void flush(GUI::Handle page, GFX::Pass &pass);

void draw(GFX::Pass &pass);

void state(SHELL::Session &session);

}  // namespace SOUND::VIEWS::DEVELOPER
