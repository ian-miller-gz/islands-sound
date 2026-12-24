// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "developer.internal.hpp"

namespace SOUND::VIEWS::DEVELOPER::NODE {

constexpr STRING::Hot X = "x", Y = "y", W = "w", H = "h", PAD = "pad";
constexpr STRING::Hot SIZE = "size", PITCH = "pitch", STYLE = "style",
                      TEXT = "text";
constexpr STRING::Hot VISIBLE = "visible", YES = "true", NO = "false";
constexpr STRING::Hot NUMBERS[] = {X, Y, W, H, PAD, SIZE, PITCH};

auto field(GUI::Properties &properties, const String &key) -> Float *;

auto shown(const String &key) -> String;

void turn(const String &key, const String &value);

auto named(const String &key) -> PROPOSALS::Change;

auto look() -> GUI::Look;

void shift(Float across, Float down);

void restore();

}  // namespace SOUND::VIEWS::DEVELOPER::NODE

namespace SOUND::VIEWS::DEVELOPER::WORDING {

auto label(const Control &control) -> String;

auto tooltip(const Control &control) -> String;

}  // namespace SOUND::VIEWS::DEVELOPER::WORDING
