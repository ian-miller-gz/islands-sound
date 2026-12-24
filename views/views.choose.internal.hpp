// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.choose.hpp"

namespace SOUND::VIEWS::CHOOSE {

struct Choice {
  Kind kind = KEY;
  Whole at = 0;
  Place place;
  GUI::Handle page = GUI::NONE;
  String scale;
};

auto held() -> Choice &;

struct List {
  STRING::Hot claim = "";
  void (*raise)() = nullptr;
  void (*took)(Whole row) = nullptr;
};

namespace LISTS {
extern const List KEYS, SCALES, TONICS, METRES;
}  // namespace LISTS

void keyed(Whole tonic, const String &scale);

void listed(
  const List &list, const Vector<String> &rows, const Vector<String> &tips,
  Whole ticked);

namespace FIELD {
void raise();
auto standing() -> Flag;
void frame();
}  // namespace FIELD

namespace VALUES {
auto head(Kind kind) -> String;
auto worded(const Choice &choice) -> String;
auto entered(const Choice &choice, const String &run) -> Flag;
}  // namespace VALUES

}  // namespace SOUND::VIEWS::CHOOSE
