// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include <common.hpp>
#include <island/gui/gui.hpp>

namespace SOUND::VIEWS::TABS {

constexpr Whole THEME = 0;

struct Tab {
  STRING::Hot id = "";
  std::span<const STRING::Hot> shows;
  void (*stood)(GUI::Handle page) = [](GUI::Handle) {};
  void (*turn)(GUI::Handle page) = [](GUI::Handle) {};
};

auto offer(const Tab &tab) -> Flag;

void paged(GUI::Handle page, Whole tab);

void turned(GUI::Handle page);

}  // namespace SOUND::VIEWS::TABS
