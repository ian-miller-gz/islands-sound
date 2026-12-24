// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"
#include "../control.hpp"
#include "../history.hpp"
#include "../master.hpp"
#include "commands.held.hpp"

namespace SOUND::COMMANDS {

auto stated(const Change &change) -> String;

auto state(const Change &change, const String &value) -> Flag;

auto kept(Change change, const String &said = String()) -> Flag;

auto severed(const Vector<Wire> &stood) -> Graph;

struct Gathered : SHELL::Session {
  Vector<String> lines;
  void print(const String &line) override { lines.push_back(line); }
  void clear() override {}
  void close() override {}
};

}  // namespace SOUND::COMMANDS
