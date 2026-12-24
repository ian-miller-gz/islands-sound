// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../control.hpp"
#include "../views.hpp"

namespace SOUND::VIEWS::LEVELS {

struct Heard {
  Float level, hold;
  Float since = 0.0f;
  Flag clipped = false;
};

struct Meter {
  Heard left, right;
};

constexpr Float HOT = -6.0f;

void frame();

auto meter(const String &root) -> const Meter &;

void cleared(const String &root);

auto share(Float level) -> Float;

auto address(const String &root, Whole parameter) -> Address;
auto described(const Address &address) -> AUDIO::PLUGIN::Control;

auto value(const Address &address) -> Float;

void turn(const Address &address, Float value);

void put(const Address &address, Float value);

void cell(
  GUI::Handle page, const String &id, const Address &address, Flag knob = true);

void closed(GUI::Handle page);

struct Fader {
  String cap;
  Float run = 0.0f;
  String typed;
};

void fader(GUI::Handle page, const Fader &fader, const Address &address);

void offer(const String &id, const Address &address, const String &typed);

auto offered(GUI::Handle page) -> Flag;

void menu(GUI::Handle page);

}  // namespace SOUND::VIEWS::LEVELS

namespace SOUND::VIEWS::LEVELS::BARS {

struct Shape {
  GUI::Extent size;
  Flag across = false;
};

void build(GUI::Handle page, const String &parent, const String &id);

void draw(
  GUI::Handle page, const String &id, const Shape &shape, const Meter &meter);

}  // namespace SOUND::VIEWS::LEVELS::BARS
