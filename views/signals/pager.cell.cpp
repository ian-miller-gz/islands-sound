// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <string>

#include "../../kind.hpp"
#include "signals.panel.hpp"

namespace {
using namespace SOUND;

using VIEWS::SIGNALS::PAGER::NUMBER;

constexpr Float LEAST = 0.0f;
constexpr Float RESTING = 1.0f;
constexpr GUI::Dial::Graphic LETTERED = GUI::Dial::NONE;

struct Held {
  Float number = ::RESTING;
};

VIEWS::Sided<Held> held;
VIEWS::WINDOWS::Each<VIEWS::TOOLS::Shown> shown;
VIEWS::WINDOWS::Each<Flag> stood;
VIEWS::WINDOWS::Each<Whole> born;

void shaped(GUI::Handle page) {
  if (VIEWS::reborn(::born())) ::stood() = false;
  GUI::set(
    page, ::NUMBER,
    GUI::Dial{
      ::LEAST, Float(VIEWS::SIGNALS::FULL), ::RESTING, VIEWS::SIGNALS::FULL,
      ::LETTERED});
  if (::stood()) return;
  ::shown().known = false;
  ::stood() = true;
}

void taken(GUI::Handle page) {
  if (!GUI::GET::committed(page, ::NUMBER)) return;
  GUI::edit(page, "");
  GUI::set(
    page, ::NUMBER,
    GUI::Value{std::strtof(GUI::GET::text(page, ::NUMBER).c_str(), nullptr)});
}

}  // namespace

void SOUND::VIEWS::SIGNALS::PAGER::dial(GUI::Handle page) {
  ::shaped(page);
  ::taken(page);
  TOOLS::sync(page, ::NUMBER, ::held().number, ::shown());
  if (GUI::GET::editing(page) != ::NUMBER)
    GUI::set(page, ::NUMBER, GUI::Text{std::to_string(Whole(::held().number))});
}

auto SOUND::VIEWS::SIGNALS::number() -> Whole {
  if (paged() != KIND::CONTROL) return NONE;
  return Whole(::held().number);
}

void SOUND::VIEWS::SIGNALS::number(Whole paged) {
  ::held().number = Float(std::min(paged, FULL));
}
