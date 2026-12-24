// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../history.hpp"

namespace SOUND::HISTORY::WORD {

constexpr STRING::Hot DIAL = "dial";
constexpr STRING::Hot LENGTH = "length";
constexpr STRING::Hot COLOUR = "colour";
constexpr STRING::Hot ADMIT = "admit";
constexpr STRING::Hot BYPASS = "bypass";
constexpr STRING::Hot KIND = "kind";

}  // namespace SOUND::HISTORY::WORD

namespace SOUND::COMMANDS::CHANGE {

auto named(const Change &change) -> String;
auto named(const Change &change, const String &value) -> Flag;

auto bussed(const Change &change) -> String;
auto bussed(const Change &change, const String &value) -> Flag;

auto homed(const Change &change) -> String;
auto homed(const Change &change, const String &value) -> Flag;

auto quieted(const Change &change) -> String;
auto quieted(const Change &change, const String &value) -> Flag;

auto scripted(const Change &change) -> String;
auto scripted(const Change &change, const String &value) -> Flag;

auto paced(const Change &change) -> String;
auto paced(const Change &change, const String &value) -> Flag;

auto metred(const Change &change) -> String;
auto metred(const Change &change, const String &value) -> Flag;

auto keyed(const Change &change) -> String;
auto keyed(const Change &change, const String &value) -> Flag;

auto flagged(const Change &change) -> String;
auto flagged(const Change &change, const String &value) -> Flag;

auto looped(const Change &change) -> String;
auto looped(const Change &change, const String &value) -> Flag;

auto ended(const Change &change) -> String;
auto ended(const Change &change, const String &value) -> Flag;

auto dialled(const Change &change) -> String;
auto dialled(const Change &change, const String &value) -> Flag;

auto redialled(const String &node, Whole parameter, Float value) -> Flag;

auto lengthened(const Change &change) -> String;
auto lengthened(const Change &change, const String &value) -> Flag;

auto admitted(const Change &change) -> String;
auto admitted(const Change &change, const String &value) -> Flag;

auto bypassed(const Change &change) -> String;
auto bypassed(const Change &change, const String &value) -> Flag;

auto kinded(const Change &change) -> String;
auto kinded(const Change &change, const String &value) -> Flag;

}  // namespace SOUND::COMMANDS::CHANGE
