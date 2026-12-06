// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "params.internal.hpp"

namespace SOUND::VIEWS::RACK {

constexpr Whole ABREAST = 4;
constexpr STRING::Hot GROUND = "ground";
constexpr STRING::Hot TITLED = "title";

struct Band {
  String title;
  STRING::Hot dress = nullptr;
  Flag opens = false;
  Flag closes = false;
  Vector<Whole> cells;
};

struct Lay {
  Float column = 0.0f;
  Float west = 0.0f;
  Float wide = 0.0f;
};

struct Plan {
  Vector<Row> rows;
  Vector<Band> bands;
  Whole abreast = 1;
  Float gutter = 0.0f;
  Float wide = 0.0f;
  Float column = 0.0f;
};

auto bands(const Vector<Row> &wanted, Whole abreast) -> Vector<Band>;
auto planned(GUI::Handle page) -> Plan;
void pin(Whole abreast);
auto celled(const String &band, Whole place) -> String;
auto banded(const Plan &plan, Whole row) -> Whole;
auto celled(GUI::Handle page, const Plan &plan, Whole row) -> String;
auto pointed(const Plan &plan, const String &target) -> Whole;

auto asked() -> Whole;

void lay(
  GUI::Handle page, const String &cell, const Plan &plan, const Band &band);

auto column(GUI::Handle page, const Vector<Row> &wanted, Float wide) -> Float;
void seat(GUI::Handle page, const String &cell, const Row &row, const Lay &lay);
void title(GUI::Handle page, const String &cell, const Row &row, Float column);
void show(GUI::Handle page, const String &cell, const Row &row, const Lay &lay);

void follow(GUI::Handle page, const Plan &plan);
void closed(GUI::Handle page);

void panels(SHELL::Session &session);
void abreast(SHELL::Session &session);

}  // namespace SOUND::VIEWS::RACK
