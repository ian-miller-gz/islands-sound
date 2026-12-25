// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../kind.hpp"
#include "../score.hpp"
#include "../shape.hpp"
#include "stock.samples.hpp"

namespace SOUND::EVENT {

enum : Whole { NUMBER, SYMBOL, TRUTH, ACT };

constexpr STRING::Hot NAMES[] = {"number", "symbol", "truth", "act"};

}  // namespace SOUND::EVENT

namespace SOUND {

struct Address {
  String node;
  Whole parameter = 0;
};

struct Value {
  Address address;
  Float value = 0.0f;
  Flag overridden = false;
};

struct Binding {
  Address address;
  Whole number = NONE;
  Whole channel = NONE;
  String device;
  Flag pickup = false;
};

struct Placed {
  String node;
  Whole place = NONE;
};

struct Holdings {
  Vector<Value> values;
  Vector<Binding> bindings;
  Vector<Placed> places;
};

struct Take {
  String path;
  Samples lanes;
  Flag cut = false;
  Flag unread = false, rough = false;
  Whole stated = 0;
};

struct Point {
  Whole at = 0;
  Float value = 0.0f;
  Whole shape = SHAPE::LINE;
  Float bend = 0.0f;
  auto operator==(const Point &) const -> bool = default;
};

struct Curve {
  Address address;
  Vector<Point> points;
};

struct Turn {
  Whole at = 0;
  Whole number = 0;
  Float value = 0.0f;
  Whole shape = SHAPE::HOLD;
  Float bend = 0.0f;
  auto operator==(const Turn &) const -> bool = default;
};

struct Choice {
  Whole at = 0;
  Whole program = 0;
};

struct Event {
  Whole at = 0;
  Whole kind = EVENT::NUMBER;
  String text;
  auto operator==(const Event &) const -> bool = default;
};

struct Touched {
  Flag whole = false;
  Vector<Whole> stocks;
  Vector<Whole> entered;
};

struct Stock {
  Whole kind = KIND::NOTES;
  String name;
  Whole length = 0;
  Score score;
  Take take;
  Curve curve;
  Vector<Turn> turns;
  Vector<Choice> choices;
  Vector<Event> events;
};

}  // namespace SOUND
