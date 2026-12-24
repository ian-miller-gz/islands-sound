// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../commands.hpp"
#include "commands.offer.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot DROP = "drop";
constexpr STRING::Hot RENAME = "rename";
constexpr STRING::Hot AS = " as ";

auto rest(const SHELL::Session &session, Whole from) -> String {
  String name;
  for (Whole at = from; at < session.arguments.size(); ++at)
    name += (name.empty() ? "" : " ") + session.arguments[at];
  return name;
}

void shelved(SHELL::Session &session) {
  const Whole count = session.arguments.size();
  if (count > 2 && session.arguments[1] == ::DROP)
    return session.print(COMMANDS::erase(::rest(session, 2)).line);
  const String asked = ::rest(session, 2);
  const Whole cut = asked.rfind(::AS);
  if (count > 4 && session.arguments[1] == ::RENAME && cut != String::npos)
    return session.print(
      COMMANDS::rename(
        asked.substr(0, cut), asked.substr(cut + String(::AS).size()))
        .line);
  COMMANDS::saved(session);
}

[[maybe_unused]] const Flag offered = COMMANDS::offer(
  {{"sessions", "", ::shelved},
   {"unsaved", "", COMMANDS::unsaved}});

}  // namespace
