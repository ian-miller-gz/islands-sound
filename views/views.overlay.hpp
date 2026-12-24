// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>
#include <island/gui/gui.hpp>
#include <island/input.hpp>
#include <shell.hpp>

namespace SOUND::VIEWS::OVERLAY {

struct Overlay {
  void (*open)(STRING::Hot assets) = [](STRING::Hot) {};
  void (*close)() = [] {};

  Flag (*hold)() = [] { return false; };

  Flag (*handed)() = [] { return false; };
  GUI::Handle (*panel)() = [] { return GUI::NONE; };

  INPUT::KEYS::Event (*unclaimed)() = [] { return INPUT::KEYS::Event{}; };

  void (*frame)() = [] {};

  void (*flush)(GUI::Handle page, GFX::Pass &pass) =
    [](GUI::Handle page, GFX::Pass &pass) { GUI::flush(page, pass); };

  void (*draw)(GFX::Pass &pass) = [](GFX::Pass &) {};

  STRING::Hot name = "", usage = "";
  void (*told)(SHELL::Session &session, const String &usage) =
    [](SHELL::Session &, const String &) {};
};

auto offer(const Overlay &overlay) -> Flag;

auto get() -> const Overlay &;

}  // namespace SOUND::VIEWS::OVERLAY
