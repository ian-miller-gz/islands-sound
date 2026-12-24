// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/nga.hpp>

#include "piano.ruler.hpp"

namespace SOUND::VIEWS::ROLL {

void bars();

namespace SHED {
void bars();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL

namespace SOUND::VIEWS::ROLL::BARS {

using Bar = SOUND::Span;

struct Row {
  STRING::Hot label = "", tip = "";
  void (*act)(const Bar &bar) = nullptr;
  auto (*shown)(const Bar &bar) -> Flag = nullptr;
};

auto offered(const Bar &bar) -> Vector<Row>;

auto pointed(const GUI::NGA::Ask &ask) -> Bar;

auto played() -> Bar;
auto hung(const Bar &bar) -> GUI::Position;

void washed(const Bar &bar);

void revealed(const Bar &bar);

}  // namespace SOUND::VIEWS::ROLL::BARS
