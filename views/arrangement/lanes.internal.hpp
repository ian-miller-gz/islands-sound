// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.letters.hpp"
#include "arrangement.internal.hpp"
#include "bands.internal.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

struct Stand {
  Whole track = 0, lane = 0;
  String id;
  String name, standing;
  STRING::Hot kind = "";
  String dress;
  Flag laden = false;
  Flag hears = false;
  Flag shelved = false;
  String root;
  String fold;
};

auto berth(Whole row) -> String;

struct Hands {
  void (*hang)(const String &id) = nullptr;
  void (*drop)(const String &id) = nullptr;
};

void pooled(Pool &pool, Whole count, const Hands &hands);

void cells(const Vector<Stand> &stands);

auto ground(const String &id) -> String;

void dress(const Vector<Stand> &stands);

void parting();

auto cell(const String &id) -> String;

auto level() -> Float;

void naming(const String &id);

void named(const Stand &stand, Whole row);

void hushes(const Vector<Stand> &stands);
constexpr Float FLOOR = 13.0f;
constexpr Float LINE = 16.0f;
constexpr Float SIDE = 22.0f;
constexpr Float STEP = 29.0f;

void routes(const Vector<Stand> &stands);

void doors();
void doors(const Vector<Stand> &stands);

auto caret(const String &id) -> String;
void carets(const Vector<Stand> &stands);

constexpr Float ARM = 28.0f;

namespace HEAD {

constexpr Float TYPE = CURB + PAD;
constexpr Float DOORS = TYPE + LINE + PAD;
constexpr Float ROUTE = DOORS + ARM + PAD;
constexpr Float CENTRED = (ARM - SIDE) / 2.0f;
constexpr Float EAST = GUTTER - INSET;
constexpr Float FOLD = INSET;
constexpr Float RECORD = FOLD + SIDE + CURB;
constexpr Float SOLO = EAST - SIDE;
constexpr Float MUTE = SOLO - STEP;

}  // namespace HEAD
auto armer(const String &id) -> String;
void arms(const Vector<Stand> &stands);
void arm(const Stand &stand);
auto shut(const String &track, const String &lane) -> Flag;

auto shut(Whole band) -> Flag;

auto ribbon(Whole row) -> String;
auto hushers(Whole row) -> Vector<String>;
void hang(Whole row);
void hushes(const Ribbon &run, Whole row);
auto doored(const String &id) -> Flag;

namespace LEVEL {

auto doors(Whole row) -> Vector<String>;
void hang(Whole row);
void run(const Ribbon &run, Whole row);

}  // namespace LEVEL

auto overridden() -> Vector<Row>;
void wear();

}  // namespace SOUND::VIEWS::ARRANGEMENT
