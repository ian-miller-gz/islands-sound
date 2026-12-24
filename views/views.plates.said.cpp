// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../commands.hpp"
#include "views.ask.hpp"
#include "views.file.hpp"
#include "views.hpp"
#include "views.plates.hpp"

namespace {
using namespace SOUND;

void plates(SHELL::Session &session) {
  const GUI::Handle page = VIEWS::document();
  session.print(
    std::format("session {}", String(GUI::GET::text(page, "session.name"))));
  if (VIEWS::FILE::sheeted())
    session.print(std::format(
      "sheet name {} note {}", String(GUI::GET::text(page, "file.name")),
      String(GUI::GET::text(page, "file.note"))));
  if (VIEWS::FILE::shelved())
    session.print(std::format(
      "shelf {} note {}", VIEWS::FILE::listed(),
      String(GUI::GET::text(page, "shelf.note"))));
  if (VIEWS::leaving())
    session.print(
      std::format("left {}", String(GUI::GET::text(page, "left.note"))));
  if (VIEWS::recovering())
    session.print(std::format(
      "recovery {}", String(GUI::GET::text(page, "recovery.note"))));
  for (const String &line : {VIEWS::ASK::stated(), VIEWS::TOLD::stated()})
    if (!line.empty()) session.print(line);
}

[[maybe_unused]] const Flag offered = COMMANDS::offer(
  {{"plates", "", ::plates}});

}  // namespace
