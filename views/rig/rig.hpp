// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>
#include <island/gui/gui.hpp>

namespace SOUND::VIEWS::RIG {

struct Source {
  STRING::Hot name = nullptr;
  auto (*published)() -> AUDIO::PLUGIN::Control = nullptr;
  auto (*read)() -> Float = nullptr;
  void (*write)(Float value) = nullptr;
  Flag choice = false;
};

constexpr STRING::Hot PATTERN = "rig";
constexpr STRING::Hot NAMED = "name";
constexpr STRING::Hot STEPPED = "steps";
constexpr STRING::Hot DIALLED = "dial";
constexpr STRING::Hot BOUND = "bound";
constexpr STRING::Hot SET = "set";
constexpr STRING::Hot BYPASSED = "bypass";
constexpr STRING::Hot RESTORED = "restore";
constexpr STRING::Hot HINTS[] = {"restore.hint", "warn.hint", "arm.hint"};
constexpr STRING::Hot WARNED = "warn";
constexpr STRING::Hot ARMED = "arm";
constexpr STRING::Hot SWITCHED = "switch";
constexpr STRING::Hot LIT = "switchlit";

constexpr Float LETTER = 15.0f;
constexpr Float AIR = 10.0f;

struct Seat {
  Float column = 0.0f;
  Float room = 0.0f;
  Float gap = 0.0f;
  Float west = 0.0f;
  Flag listed = false;
  Flag broad = false;
};

auto dressed(GUI::Handle page, const AUDIO::PLUGIN::Control &published)
  -> GUI::Dial;
auto drawn(const AUDIO::PLUGIN::Control &published, Float value) -> Float;
auto read(const AUDIO::PLUGIN::Control &published, Float held) -> Float;
void stand(
  GUI::Handle page, const String &dial, const AUDIO::PLUGIN::Control &published,
  Float value);
auto worded(const AUDIO::PLUGIN::Control &published, Float value) -> String;
auto worded(
  const AUDIO::PLUGIN::Control &published, Float value, const String &reading)
  -> String;
auto places(const String &reading) -> Whole;
auto stepped(const AUDIO::PLUGIN::Control &published, Float value) -> Whole;
auto valued(const AUDIO::PLUGIN::Control &published, Whole step) -> Float;
auto listed(const AUDIO::PLUGIN::Control &published) -> Flag;

auto column(GUI::Handle page, STRING::Hot list, const Vector<String> &names)
  -> Float;
void seat(GUI::Handle page, const String &cell, const Seat &seat);

auto cut(GUI::Handle page, const String &cell, const String &whole) -> String;
void wear(
  GUI::Handle page, const String &cell, const AUDIO::PLUGIN::Control &published,
  Float value);
auto asked(GUI::Handle page, const String &cell) -> Flag;

auto fitted(GUI::Handle page, const String &dial, const String &whole)
  -> String;

auto rested(GUI::Handle page, const String &dial) -> Flag;

auto typing(GUI::Handle page, const String &dial) -> Flag;
void fill(GUI::Handle page, const String &dial, const String &run);
void open(
  GUI::Handle page, const String &dial, const String &whole, const String &cut);

void title(GUI::Handle page, const String &cell, const String &whole);

struct Shown {
  const AUDIO::PLUGIN::Control &published;
  Float value = 0.0f;
  Flag choice = false;
  String said;
};
void draw(GUI::Handle page, const String &cell, const Shown &shown);

void turn(
  GUI::Handle page, const String &cell, const Source &source, Float column);

auto thrown(const AUDIO::PLUGIN::Control &published, Float value)
  -> STRING::Hot;
auto lamped(
  const AUDIO::PLUGIN::Control &published, Float value, const String &said)
  -> String;
void thrown(
  GUI::Handle page, const String &dial, const AUDIO::PLUGIN::Control &published,
  Float value);

}  // namespace SOUND::VIEWS::RIG
