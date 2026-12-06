// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../inventory.hpp"
#include "../../kind.hpp"
#include "signals.events.hpp"

namespace {
constexpr STRING::Hot COUNT = "events {}";
constexpr STRING::Hot MARKED = "mark {} at {} {} {}";
}  // namespace

void SOUND::VIEWS::SIGNALS::EVENTS::state(SHELL::Session &session) {
  if (paged() != KIND::LOGIC) return;
  const Vector<Mark> marks = gathered();
  if (marks.empty()) return;
  session.print(std::format(::COUNT, marks.size()));
  for (Whole n = 0; n < marks.size(); ++n)
    session.print(std::format(
      ::MARKED, n, marks[n].at, EVENT::NAMES[marks[n].kind], marks[n].text));
}
