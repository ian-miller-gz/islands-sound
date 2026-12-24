// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../inventory.hpp"
#include "commands.counted.hpp"
#include "commands.events.hpp"
#include "commands.fire.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole PLACE = 2;
constexpr Whole TEXT = 3;
constexpr STRING::Hot GAP = " ";

auto shown(Whole stock, const Event &event) -> String {
  return std::format(
    "event {} at {} {} {}", stock, event.at, EVENT::NAMES[event.kind],
    event.text);
}

auto refused(Whole stock) -> STRING::Hot {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  if (stock >= stocks.size()) return "no such stock";
  const Whole kind = stocks[stock].kind;
  return kind == KIND::LOGIC ? KIND::GET::rest(kind) : "logic only";
}

void event(SHELL::Session &session) {
  const Vector<String> &arguments = session.arguments;
  if (arguments.size() < ::TEXT)
    return session.print("event <stock> <at> <text ...>");
  if (!COMMANDS::numbered(session, 1, 2)) return;
  const Whole stock = COMMANDS::counted(arguments[1]);
  const Whole at = COMMANDS::counted(arguments[::PLACE]);
  String text;
  for (Whole part = ::TEXT; part < arguments.size(); ++part)
    text += (text.empty() ? String() : ::GAP) + arguments[part];
  const String refusal = COMMANDS::evented(stock, at, text);
  if (!refusal.empty()) return session.print(refusal);
  session.print(::shown(stock, *INVENTORY::cued(stock, at)));
}

void unevent(SHELL::Session &session) {
  const Vector<String> &arguments = session.arguments;
  if (arguments.size() <= ::PLACE) return session.print("unevent <stock> <at>");
  const Whole stock = COMMANDS::counted(arguments[1]);
  const Whole at = COMMANDS::counted(arguments[::PLACE]);
  const STRING::Hot refusal = ::refused(stock);
  if (refusal[0] != '\0')
    return session.print(std::format("unevent refused: {}", refusal));
  if (!COMMANDS::unevented(stock, at))
    return session.print("unevent refused: no such event");
  session.print(std::format("unevent {} at {}", stock, at));
}

void events(SHELL::Session &session) {
  if (session.arguments.size() < ::PLACE)
    return session.print("events <stock>");
  const Whole stock = COMMANDS::counted(session.arguments[1]);
  if (stock >= INVENTORY::held().stocks.size())
    return session.print("events refused: no such stock");
  const Vector<Event> &held = INVENTORY::held().stocks[stock].events;
  for (const Event &one : held) session.print(::shown(stock, one));
  session.print(std::format("events {}", held.size()));
}

}  // namespace

auto SOUND::COMMANDS::evented(Whole stock, Whole at, const String &text)
  -> String {
  const STRING::Hot refusal = ::refused(stock);
  if (refusal[0] != '\0') return std::format("event refused: {}", refusal);
  const Whole kind = read(text);
  if (kind == NONE) return std::format("event refused: {}", unread(text));
  kept(
    {.word = HISTORY::WORD::EVENT,
     .at = std::format("{} {}", stock, at),
     .now = std::format("{} {}", EVENT::NAMES[kind], text)});
  return String();
}

auto SOUND::COMMANDS::unevented(Whole stock, Whole at) -> Flag {
  return INVENTORY::cued(stock, at) != nullptr &&
         kept(
           {.word = HISTORY::WORD::EVENT,
            .at = std::format("{} {}", stock, at)});
}

auto SOUND::COMMANDS::logic() -> Vector<SHELL::Command> {
  return {
    {"event", "", ::event},
    {"unevent", "", ::unevent},
    {"events", "", ::events},
    {"executed", "", COMMANDS::executed},
    {"gated", "", COMMANDS::gated}};
}
