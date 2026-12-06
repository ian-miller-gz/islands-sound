// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "arrangement.internal.hpp"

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
  Flag bare = false;
};

void cells(const Vector<Stand> &stands);

auto cell(const String &id) -> String;

void naming(const String &id);

void named(const Stand &stand, Whole row);

void hushes(const Vector<Stand> &stands);
constexpr Float SIDE = 16.0f;
constexpr Float STEP = SIDE + 2.0f;
constexpr Float SMALL = 9.0f;

void routes(const Vector<Stand> &stands);

void doors();
void doors(const Vector<Stand> &stands);

constexpr Float ARM = 28.0f;
auto armer(const String &id) -> String;
void arms(const Vector<Stand> &stands);
void arm(const Stand &stand);
auto shut(const String &track, const String &lane) -> Flag;

auto shut(Whole band) -> Flag;

auto overridden() -> Vector<Row>;
void wear();

}  // namespace SOUND::VIEWS::ARRANGEMENT
