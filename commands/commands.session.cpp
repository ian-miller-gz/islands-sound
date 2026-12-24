// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../control.hpp"
#include "../graph.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../session.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../commands.hpp"

using namespace SOUND;

namespace {

constexpr STRING::Hot SPACE = " ";

auto named(const SHELL::Session &session) -> String {
  String name;
  for (Whole word = 1; word < session.arguments.size(); ++word)
    name += (name.empty() ? "" : ::SPACE) + session.arguments[word];
  return name;
}

}  // namespace

void SOUND::COMMANDS::document(SHELL::Session &session) {
  session.print(
    std::format(
      "session {} {} tracks {} stocks {} nodes {} recents",
      SESSION::held().name.empty() ? "unnamed" : SESSION::held().name.c_str(),
      TIMELINE::held().tracks.size(), INVENTORY::held().stocks.size(),
      GRAPH::held().nodes.size(), SESSION::held().recents.size()));
}

void SOUND::COMMANDS::save(SHELL::Session &session) {
  if (session.arguments.size() < 2) return session.print("save <name>");
  said(session, save(::named(session)).line);
}

void SOUND::COMMANDS::husks(SHELL::Session &session) {
  const Vector<Husk> held = SESSION::husks();
  session.print(std::format("husks {}", held.size()));
  for (const Husk &husk : held)
    session.print(
      std::format(
        "{} {}", husk.half.empty() ? String("row") : husk.half, husk.line));
}

void SOUND::COMMANDS::saved(SHELL::Session &session) {
  const Vector<String> kept = SESSION::names();
  session.print(std::format("sessions {}", kept.size()));
  for (const String &name : kept) session.print(name);
}

void SOUND::COMMANDS::open(SHELL::Session &session) {
  if (session.arguments.size() < 2) return session.print("open <name>");
  said(session, open(::named(session)).line);
}

void SOUND::COMMANDS::said(SHELL::Session &session, const String &lines) {
  for (Whole from = 0, at = 0; at <= lines.size(); ++at)
    if (at == lines.size() || lines[at] == '\n') {
      session.print(lines.substr(from, at - from));
      from = at + 1;
    }
}
