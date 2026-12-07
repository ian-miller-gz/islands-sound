// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <common.hpp>

#include "../graph.hpp"
#include "../text.hpp"

#include "views.controls.hpp"
#include "views.internal.hpp"
#include "views.tooltips.hpp"
#include "views.split.internal.hpp"

namespace {
using namespace SOUND;
namespace WINDOWS = SOUND::VIEWS::WINDOWS;

WINDOWS::Each<VIEWS::SPLIT::Second> seconds;
Vector<String> roots;
Vector<Byte> bytes;
String stem;

}  // namespace

void SOUND::VIEWS::SPLIT::mount(STRING::Hot assets, STRING::Hot layout) {
  ::stem = assets;
  ::bytes = IO::read(String(assets) + layout);
  ::roots = read(::bytes);
  if (TEXT::lay(sheet())) TOOLTIPS::lay(sheet());
  mount();
}

void SOUND::VIEWS::SPLIT::mount() {
  unmount();
  ::seconds().page = GUI::load(named().c_str(), ::bytes);
  if (TEXT::lay(::seconds().page)) TOOLTIPS::lay(::seconds().page);
}

void SOUND::VIEWS::SPLIT::unmount() {
  if (::seconds().page != GUI::NONE) GUI::remove(::seconds().page);
  ::seconds() = {};
}

auto SOUND::VIEWS::SPLIT::layout() -> const Vector<Byte>& { return ::bytes; }

auto SOUND::VIEWS::SPLIT::second() -> GUI::Handle { return ::seconds().page; }

auto SOUND::VIEWS::beneath() -> Flag {
  const GUI::Handle page = ::seconds().page;
  return page != GUI::NONE && sheet() == page;
}

auto SOUND::VIEWS::side() -> Whole {
  return WINDOWS::current() * PAGES + (beneath() ? 1 : 0);
}

auto SOUND::VIEWS::SPLIT::turned() -> Flag {
  return open() && focused() == BELOW;
}

auto SOUND::VIEWS::SPLIT::home() -> GUI::Handle {
  const GUI::Handle lent = ::seconds().lent;
  return lent == GUI::NONE ? sheet() : lent;
}

SOUND::VIEWS::SPLIT::Turn::Turn(Flag wanted)
    : on(
        wanted && ::seconds().page != GUI::NONE &&
        ::seconds().lent == GUI::NONE) {
  if (!on) return;
  ::seconds().lent = sheet();
  sheet() = ::seconds().page;
}

SOUND::VIEWS::SPLIT::Turn::~Turn() {
  if (!on) return;
  sheet() = ::seconds().lent;
  ::seconds().lent = GUI::NONE;
}

auto SOUND::VIEWS::SPLIT::seconded() -> Second& { return ::seconds(); }

auto SOUND::VIEWS::SPLIT::roots() -> const Vector<String>& { return ::roots; }

auto SOUND::VIEWS::SPLIT::named() -> String {
  const Whole window = WINDOWS::current();
  if (window == WINDOWS::HOME) return ::stem + LOWER;
  return ::stem + WINDOWS::NAMES[window] + DOT + LOWER;
}
