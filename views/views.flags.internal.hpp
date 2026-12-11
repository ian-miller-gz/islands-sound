// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.flags.hpp"
#include "views.internal.hpp"

namespace SOUND::VIEWS::FLAGS {

constexpr STRING::Hot SPAN = "span";

struct Seat {
  String strip;
  Whole loops = 0, tags = 0;
};

auto numbered(const String &strip, STRING::Hot kind, Whole at) -> String;

auto named(const String &strip, STRING::Hot kind, STRING::Hot part) -> String;

auto seated(const String &strip) -> Seat &;

auto stood() -> const Vector<Seat> &;

void loops(Seat &seat, Whole count);

void tags(Seat &seat, Whole count);

struct Laid {
  String strip;
  Float west = 0.0f, scale = 0.0f;
  Fold fold = nullptr;
  Flag free = false;
};

auto placed(const Laid &laid, Whole frames) -> GUI::Position;

void washes(const Seat &seat, const Laid &laid, Float down, Vector<Cloth> &row);

}  // namespace SOUND::VIEWS::FLAGS
