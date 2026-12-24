// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/stroke.hpp>
#include <island/input.hpp>

namespace SOUND::VIEWS {

void polled();

void tipped();
auto struck() -> INPUT::KEYS::Event;
void listen(Flag on);
auto listening() -> Flag;

struct Hearing {
  explicit Hearing(Whole region);
  ~Hearing();
  Hearing(const Hearing &) = delete;
  auto operator=(const Hearing &) -> Hearing & = delete;
  Flag before = true;
};
void draw(const GUI::SAC::STROKE::Mode &mode);
auto escaped() -> Flag;

void latched(const INPUT::KEYS::Event &key);
auto lasted() -> Flag;
auto undoing(const INPUT::KEYS::Event &key) -> Flag;
auto journaled(const INPUT::KEYS::Event &key) -> Flag;

auto folded(Whole code) -> Whole;

struct Chord {
  INPUT::KEYS::Action action = INPUT::KEYS::TEXT;
  Whole code = 0;
  Flag control = false, shift = false;
  auto operator==(const Chord &) const -> Flag = default;
};

auto matched(const Chord &chord, const INPUT::KEYS::Event &key) -> Flag;

auto chorded(const Chord &chord) -> Flag;

void lettering();

auto lettered() -> Flag;

auto spelling() -> Flag;

void leaping();

auto leapt() -> Flag;

}  // namespace SOUND::VIEWS

namespace SOUND::VIEWS::GET {

auto gesture() -> GUI::SAC::STROKE::Gesture;

}  // namespace SOUND::VIEWS::GET
