// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.flags.hpp"

namespace SOUND::VIEWS::FLAGS {

constexpr STRING::Hot SPAN = "span";

struct Seat {
  String strip;
  Whole loops = 0, tags = 0;
  Flag still = false;
};

void stilled(Seat &seat, Flag still);

void bounded(const Seat &seat);

auto walled(Span pair, Flag closing) -> Span;

void worn(const Post &post);

void take(const String &strip, const Post &post);

void follow(
  const String &strip, const Vector<Post> &standing, Float west, Float scale,
  Unfold unfold);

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
  Fold shut = nullptr;
};

auto placed(const Laid &laid, Whole frames, Flag closing = false)
  -> GUI::Position;

void washes(const Seat &seat, const Laid &laid, Float down, Vector<Cloth> &row);

}  // namespace SOUND::VIEWS::FLAGS
