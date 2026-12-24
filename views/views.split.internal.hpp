// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../constants.hpp"
#include "views.split.hpp"

namespace SOUND::VIEWS::SPLIT::GROUND {

constexpr STRING::Hot UPPER = "split.upper";
constexpr STRING::Hot LOWER = "split.lower";

}  // namespace SOUND::VIEWS::SPLIT::GROUND

namespace SOUND::VIEWS::SPLIT {

constexpr STRING::Hot MAIN = "main";
constexpr STRING::Hot RIM = "split.focus";
constexpr STRING::Hot OUTLINE = "split.outline";
constexpr STRING::Hot LINE = "split.line";
constexpr STRING::Hot TOGGLE = "views.split";
constexpr STRING::Hot HANDLE = "split.handle";
inline const CONSTANTS::Constant SHARE{
  "split.share", "Share of a new split", 0.4f, 0.1f, 0.9f};
constexpr char DOT = '.';

struct Seat {
  Float foot = SHUT, depth = SHUT, bar = SHUT, least = SHUT, room = SHUT;
};

struct Second {
  GUI::Handle page = GUI::NONE;
  GUI::Handle lent = GUI::NONE;
  FIELDS::Map stood;
  Flag fresh = false;
};

auto seconded() -> Second &;

auto roots() -> const Vector<String> &;

auto named() -> String;

auto measured(GUI::Handle page) -> Seat;

void rooted(GUI::Handle page, const Seat &seat, Float tall);

void grounded(GUI::Handle page, const Seat &seat, Float tall);

void lined(GUI::Handle page);

auto heads() -> Vector<String>;

auto landed(GUI::Handle page) -> String;

auto placed(const String &id) -> Whole;

auto spotted(GUI::Handle page) -> Whole;

void pressed(GUI::Handle page);

auto last() -> Float;

void toggle();

void restore(Float tall, Float kept);

auto read(const Vector<Byte> &bytes) -> Vector<String>;

void dress(GUI::Handle page, const Vector<String> &roots);

void board(FIELDS::Map &face);
void boarded(const FIELDS::Map &face);

}  // namespace SOUND::VIEWS::SPLIT

namespace SOUND::VIEWS::SPLIT::GET {

auto handle() -> STRING::Hot;

}  // namespace SOUND::VIEWS::SPLIT::GET

namespace SOUND::VIEWS::SPLIT::HOLD {

void take();

auto keyed() -> Flag;

void shown(Flag on);

}  // namespace SOUND::VIEWS::SPLIT::HOLD

namespace SOUND::VIEWS::SPLIT::RELAY {

void watch(GUI::Handle page);

auto gripped() -> Flag;

auto deferred() -> Flag;

}  // namespace SOUND::VIEWS::SPLIT::RELAY
