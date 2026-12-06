// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../script.hpp"
#include "graph.replace.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ONLY = "script only";

void noticed(STRING::Hot said) {
  GUI::set(VIEWS::document(), VIEWS::WIRED::NOTICE, GUI::Text{said});
}

}  // namespace

void SOUND::VIEWS::WIRED::start(const String &lines) {
  const String node = replacing();
  raise(false);
  if (node.empty()) return take(SCRIPT::NAME, lines);
  if (!SCRIPT::executor(node)) return ::noticed(::ONLY);
  COMMANDS::scripted(node, lines);
  ::noticed("");
}
