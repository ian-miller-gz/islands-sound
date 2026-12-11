// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS {

struct Post {
  enum Kind { CYCLED, TAGGED, BOUND };

  Kind kind = CYCLED;
  Whole at = 0;
  Whole place = 0;
  Flag closing = false;
  String id;
};

auto posts(const String &strip) -> Vector<Post>;

void furled(const String &strip);

auto label(const Post &post) -> String;

void dropped(const Post &post, Whole place);

auto washed(Whole at) -> STRING::Hot;

using Fold = GUI::Position (*)(Float frames, Float west, Float scale);

void flagged(
  const String &strip, Float west, Float scale, Float down, Fold fold,
  Flag free);

void flagged(
  SHELL::Session &session, Whole cells, Float west, Float scale, Fold fold);

using Unfold = Whole (*)(GUI::Position point, Float west, Float scale);

auto carried() -> String &;

void handled(const String &strip, Float west, Float scale, Unfold unfold);

void offered(const Vector<Post> &posts);

constexpr Float FLY = 64.0f;
constexpr Float HOIST = 14.0f;
constexpr Float ENDED = 14.0f;
constexpr Float POLE = 2.0f;
constexpr Whole TIERS = 2;
constexpr STRING::Hot NAMED = "name";
constexpr STRING::Hot MAST = "pole";

struct Flight {
  Float place = 0.0f;
  Flag shown = true;
  Flag closing = false;
  Flag above = false;
  Float wide = FLY;
  Flag worded = false;
  Whole tier = 0;
  Float down = 0.0f;
  Flag free = false;
};

struct Cloth {
  String id;
  Flight flight;
  String stem;
  String text;
};

void flown(const String &strip, Vector<Cloth> &row);

void hoist(
  const String &strip, const String &id, STRING::Hot dress, Flag worded,
  const String &key);

void strike(const String &id);

auto region(const String &strip) -> String;

void field(const String &cloth, const String &stem);

void unfield(const String &stem);

void fielded(const String &cloth, const String &stem, const String &text);

void fly(const String &strip, const String &id, const Flight &flight);

auto planted(const String &strip, const String &id, Flag closing)
  -> GUI::Position;

}  // namespace SOUND::VIEWS
