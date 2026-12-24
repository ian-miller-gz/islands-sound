// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../history.hpp"
#include "../inventory.hpp"
#include "../session.hpp"
#include "../commands.hpp"
#include "commands.session.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot UNNAMED = "unnamed";

Whole touches = 0;

auto named() -> String {
  const String &name = SESSION::held().name;
  return name.empty() ? String(::UNNAMED) : name;
}

}  // namespace

auto SOUND::COMMANDS::moved() -> Whole {
  return HISTORY::counted() + INVENTORY::counted() - INVENTORY::landed() +
         touched();
}

void SOUND::COMMANDS::touch() { ++::touches; }

auto SOUND::COMMANDS::touched() -> Whole { return ::touches; }

void SOUND::COMMANDS::checkpoint(SHELL::Session &session) {
  session.print(
    std::format("checkpoint {} edits {}", ::named(), checkpointed()));
}

void SOUND::COMMANDS::recovery(SHELL::Session &session) {
  const String &name = SESSION::held().name;
  const Flag standing =
    SESSION::recovered(name) || !SESSION::waiting(name).empty();
  session.print(
    std::format("recovery {} {}", ::named(), standing ? "standing" : "none"));
}

void SOUND::COMMANDS::recover(SHELL::Session &session) {
  said(session, answer(true).line);
}

void SOUND::COMMANDS::unsaved(SHELL::Session &session) {
  session.print(
    std::format(
      "unsaved {}{}", dirty() ? "yes" : "no", owed() ? " recovery owed" : ""));
}

auto SOUND::COMMANDS::unnamed(Vector<String> paths) -> Vector<String> {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  std::erase_if(paths, [&stocks](const String &path) {
    return std::ranges::any_of(
      stocks, [&path](const Stock &stock) { return stock.take.path == path; });
  });
  return paths;
}

void SOUND::COMMANDS::orphaned() {
  Vector<String> loose;
  for (const Stock &stock : INVENTORY::held().stocks)
    if (INVENTORY::owned(stock.take.path)) loose.push_back(stock.take.path);
  if (loose.empty()) return;
  const Vector<String> kept = SESSION::takes(SESSION::held().name);
  std::erase_if(loose, [&kept](const String &path) {
    return std::ranges::find(kept, path) != kept.end();
  });
  shed(loose);
}
