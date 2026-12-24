// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../graph.hpp"
#include "../script.hpp"
#include "commands.change.hpp"
#include "commands.internal.hpp"
#include "commands.script.hpp"

auto SOUND::COMMANDS::CHANGE::scripted(const Change &change) -> String {
  const Whole at = GRAPH::at(change.at);
  return at == NONE ? String() : GRAPH::held().nodes[at].script;
}

auto SOUND::COMMANDS::CHANGE::scripted(
  const Change &change, const String &value) -> Flag {
  return SCRIPT::write(change.at, value);
}

auto SOUND::COMMANDS::scripted(const String &node, const String &text) -> Flag {
  return kept({.word = HISTORY::WORD::SCRIPT, .at = node, .now = text});
}
