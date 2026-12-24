// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/ladder.hpp>

#include <common.hpp>

namespace SOUND::VIEWS {

constexpr STRING::Hot CYCLE = "cycle";

constexpr STRING::Hot TAG = "tag";
constexpr STRING::Hot ENDS = "ends";

constexpr STRING::Hot OPENED = "from";
constexpr STRING::Hot CLOSED = "to";
constexpr STRING::Hot LABEL = "label";

constexpr Float BAND = 9.0f;
constexpr Float FLAG = 4.0f;

void cycled(Integer at, Whole span);

void cycled();

auto framed(Whole pulses) -> Whole;
auto pulsed(Whole frames) -> Whole;

using Pulsed = Whole (*)(Whole place);

void asked(
  const String &strip, const Vector<GUI::SAC::LADDER::Mark> &dressed,
  Whole span, Pulsed pulsed, Whole rows);

}  // namespace SOUND::VIEWS
