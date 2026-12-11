// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../onset.hpp"
#include "../../score.hpp"
#include "../views.hpp"
#include "lane.mark.hpp"

namespace SOUND::VIEWS::LANE {

auto face() -> const View &;

void marked(SHELL::Session &session);

auto marked(const FIELDS::Map &face) -> Flag;

constexpr Float UNSEEN = 0.0f;
constexpr Float UNSET = -1.0f;

struct Sight {
  GUI::NGA::Pan pan;
  GUI::NGA::Zoom zoom = {UNSEEN};
};

struct Added {
  Whole tonic = 0;
  String scale;
  Whole pitch = 0;
};

struct Face {
  String track, lane;
  GUI::NGA::Pan pan;
  GUI::NGA::Zoom zoom = {UNSEEN};
  Whole number = NONE;
  Whole drawing = 0;
  Vector<String> mapped;
  Vector<Added> added;
  Whole clip = NONE;
  Whole onsets = 0;
  Whole notes = 0;
  Whole loudness = 0;
  Whole level = 0;
  Whole spectrum = 0;
  Whole size = NONE;
  Whole scale = NONE;
  Float sense = ONSET::RESTING;
  Float gain = UNSET;
  Float range = UNSET;
  Float deep = UNSET;
  Float density = UNSET;
  Whole map = 0;
  Sight entry;
  String root;
  auto key() const -> const String & { return root.empty() ? track : root; }
};

auto faced(const Mark &mark) -> Face &;

void pin(const Face &one, Whole clip);

void scope(Face &one, Whole clip);

void unscope(Face &one);

void faces(SHELL::Session &session);

void keep(FIELDS::Map &face);

void restore(const FIELDS::Map &face);

void migrate(const FIELDS::Map &face, Whole n, Face &one);

auto words() -> Vector<SHELL::Command>;

void scripted();

}  // namespace SOUND::VIEWS::LANE
