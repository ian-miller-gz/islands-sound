// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"
#include "../history.hpp"

namespace SOUND::HISTORY::WORD {

constexpr STRING::Hot MUTE = "mute";
constexpr STRING::Hot SOLO = "solo";
constexpr STRING::Hot ORDER = "order";

}  // namespace SOUND::HISTORY::WORD

namespace SOUND::COMMANDS {

namespace CHANGE {

auto muted(const Change &change) -> String;
auto muted(const Change &change, const String &value) -> Flag;

auto soloed(const Change &change) -> String;
auto soloed(const Change &change, const String &value) -> Flag;

auto ordered(const Change &change) -> String;
auto ordered(const Change &change, const String &value) -> Flag;

}  // namespace CHANGE

auto muted(Whole track, Whole lane, Flag on) -> Flag;

auto soloed(Whole track, Whole lane, Flag adding) -> Flag;

auto unsoloed() -> Flag;

auto ordered(Whole from, Whole to) -> Flag;

auto hushed(Whole track, Whole lane) -> String;

void mute(SHELL::Session &session);

void solo(SHELL::Session &session);

void order(SHELL::Session &session);

}  // namespace SOUND::COMMANDS
