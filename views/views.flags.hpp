// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS {

constexpr Float FLY = 64.0f;
constexpr Float HOIST = 14.0f;
constexpr Float ENDED = 14.0f;
constexpr Float POLE = 2.0f;
constexpr Whole TIERS = 2;
constexpr STRING::Hot NAMED = "name";

struct Flight {
  Float place = 0.0f;
  Flag shown = true;
  Flag closing = false;
  Flag above = false;
  Float wide = FLY;
  Flag worded = false;
  Whole tier = 0;
};

struct Cloth {
  String id;
  Flight flight;
  String stem;
  String text;
};

void flown(const String &strip, Vector<Cloth> &row);

void hoist(
  const String &strip, const String &id, STRING::Hot dress, Flag worded);

void strike(const String &id);

auto region(const String &strip) -> String;

void field(const String &cloth, const String &stem);

void unfield(const String &stem);

void fielded(const String &cloth, const String &stem, const String &text);

void fly(const String &strip, const String &id, const Flight &flight);

auto planted(const String &strip, const String &id, Flag closing) -> Float;

}  // namespace SOUND::VIEWS
