// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "../text.hpp"
#include "../commands.hpp"
#include "commands.session.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot DISCARDED = "told.recovery.discarded";

Vector<String> waiting;
Flag looked = false;
Whole offered = 0;

void look() {
  ::waiting = SESSION::waiting(SESSION::held().name);
  if (!::waiting.empty()) ++::offered;
}

}  // namespace

void SOUND::COMMANDS::OWED::settled() {
  ::waiting.clear();
  ::looked = false;
}

void SOUND::COMMANDS::OWED::put() {
  ::waiting.clear();
  ::looked = true;
}

auto SOUND::COMMANDS::OWED::keys() -> const Vector<String>& {
  return ::waiting;
}

auto SOUND::COMMANDS::owed() -> Flag {
  if (std::exchange(::looked, true)) return !::waiting.empty();
  SESSION::part(SESSION::held().name);
  ::look();
  return !::waiting.empty();
}

auto SOUND::COMMANDS::offers() -> Whole { return ::offered; }

auto SOUND::COMMANDS::answer(Flag take) -> Answer {
  if (!owed()) return {"no recovery", {}, false};
  const String key = ::waiting.front();
  if (take) return recover(key);
  SESSION::forgotten(key);
  ::look();
  return {"recovery discarded", TEXT::get(::DISCARDED)};
}
