// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <iterator>

#include "../commands.hpp"
#include "../views.hpp"
#include "commands.offer.hpp"

namespace {
using namespace SOUND;
namespace WINDOWS = SOUND::VIEWS::WINDOWS;
namespace SPLIT = SOUND::VIEWS::SPLIT;

constexpr STRING::Hot HELP = "";
constexpr STRING::Hot USAGE = "pop [upper | lower | shut | front <home|away>]";
constexpr STRING::Hot REFUSED = "pop refused: region shut";
constexpr STRING::Hot ABSENT = "away refused: no window stands";
constexpr STRING::Hot UNKNOWN = "away refused: no such command";
constexpr STRING::Hot NONE_SAID = "none";
constexpr Whole VERB = 1, NOUN = 2;

auto region(const String &name) -> Whole {
  for (Whole at = 0; at < std::size(SPLIT::REGIONS); ++at)
    if (name == SPLIT::REGIONS[at]) return at;
  return NONE;
}

auto stage() -> STRING::Hot {
  if (WINDOWS::standing()) return "stands";
  return WINDOWS::asked() ? "asked" : NONE_SAID;
}

void stated(SHELL::Session &session) {
  session.print(std::format(
    "pop away {} front {}", ::stage(), WINDOWS::NAMES[WINDOWS::fronted()]));
  if (!WINDOWS::asked()) return;
  const WINDOWS::Stand stand(WINDOWS::AWAY);
  const Whole below = SPLIT::lower();
  session.print(std::format(
    "pop away upper {} lower {} split {} focus {}", VIEWS::standing(),
    below == NONE ? NONE_SAID : VIEWS::roster()[below].name, SPLIT::height(),
    SPLIT::REGIONS[SPLIT::focused()]));
}

void fronted(const String &name) {
  for (Whole at = 0; at < std::size(WINDOWS::NAMES); ++at)
    if (name == WINDOWS::NAMES[at]) WINDOWS::front(at);
}

void pop(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const String verb = said.size() > VERB ? said[VERB] : String();
  if (::region(verb) != NONE) {
    if (!WINDOWS::pop(::region(verb))) return session.print(REFUSED);
  } else if (verb == "shut") {
    WINDOWS::shut();
  } else if (verb == "front" && said.size() > NOUN) {
    ::fronted(said[NOUN]);
  } else if (!verb.empty()) {
    return session.print(USAGE);
  }
  ::stated(session);
}

void away(SHELL::Session &session) {
  if (!WINDOWS::standing()) return session.print(ABSENT);
  if (session.arguments.size() <= VERB) return session.print(UNKNOWN);
  const Vector<String> whole = session.arguments;
  session.arguments.erase(session.arguments.begin());
  for (const SHELL::Command &row : COMMANDS::table())
    if (session.arguments.front() == row.name) {
      const WINDOWS::Stand stand(WINDOWS::AWAY);
      row.action(session);
      session.arguments = whole;
      return;
    }
  session.arguments = whole;
  session.print(UNKNOWN);
}

[[maybe_unused]] const Flag offered =
  COMMANDS::offer({{"pop", HELP, ::pop}, {"away", HELP, ::away}});

}  // namespace
