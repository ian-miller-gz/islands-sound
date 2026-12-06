// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.flags.hpp"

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

}  // namespace SOUND::VIEWS::FLAGS
