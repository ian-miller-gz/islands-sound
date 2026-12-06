// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../kind.hpp"
#include "commands.offer.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NOBODY = "none";
constexpr STRING::Hot GAP = " ";

auto listed() -> String {
  String names;
  for (const Whole kind : KIND::GET::resting())
    names += (names.empty() ? String() : ::GAP) + KIND::spoken(kind);
  return names.empty() ? String(::NOBODY) : names;
}

}  // namespace

void SOUND::COMMANDS::wake(SHELL::Session &session) {
  if (session.arguments.size() < 2)
    return session.print(std::format("resting {}", ::listed()));
  const String &token = session.arguments[1];
  if (!KIND::wake(KIND::meant(token)))
    return session.print(std::format("wake refused: {}", token));
  session.print(std::format("awake {}", token));
}
