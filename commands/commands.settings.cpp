// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../commands.hpp"
#include "../render.hpp"
#include "../transport.hpp"
#include "../views.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot OWN = "own";
constexpr STRING::Hot SHADE = "shade";
constexpr STRING::Hot DEVELOPER = "developer";
constexpr STRING::Hot OFFSET = "offset";
constexpr STRING::Hot MEASURED = "measure";
constexpr STRING::Hot ON = "on";
constexpr STRING::Hot OFF = "off";
constexpr STRING::Hot NIGHT = "dark";
constexpr STRING::Hot DAY = "light";
constexpr STRING::Hot USAGE =
  "settings [own on|off | shade light|dark | developer [on|off] | "
  "offset [<ms>|measure]]";

void dress(GUI::Theme shade) {
  if (TRANSPORT::acting()) return VIEWS::TRIAL::wear(shade);
  VIEWS::TRIAL::release();
  VIEWS::shaded(shade);
}

auto switched(const String &term) -> Flag {
  return term == ::ON || term == ::OFF;
}

void shift(SHELL::Session &session) {
  const Vector<String> &given = session.arguments;
  if (given.size() > 2 && given[2] == ::MEASURED)
    COMMANDS::MEASURE::start();
  else if (given.size() > 2)
    VIEWS::OFFSET::keep(STRING::number<Float>(given[2]));
  const Whole lag = RENDER::VOICE::sight(TRANSPORT::marker().made).lag;
  for (const Integer delay : COMMANDS::MEASURE::outcome().delays)
    session.print(std::format("click late {}", delay));
  session.print(std::format(
    "offset {:.1f} ms lag {} {}", VIEWS::OFFSET::kept(), lag,
    COMMANDS::MEASURE::running() ? "measuring" : "idle"));
}

void develop(SHELL::Session &session) {
  const Vector<String> &given = session.arguments;
  if (given.size() > 2 && !::switched(given[2])) return session.print(::USAGE);
  if (given.size() > 2) VIEWS::DEVELOPER::stand(given[2] == ::ON);
  VIEWS::DEVELOPER::state(session);
}

}  // namespace

void SOUND::COMMANDS::settings(SHELL::Session &session) {
  const Vector<String> &words = session.arguments;
  if (words.size() == 1) return VIEWS::settings(session);
  if (words[1] == ::DEVELOPER) return ::develop(session);
  if (words[1] == ::OFFSET) return ::shift(session);
  if (words.size() != 3) return session.print(::USAGE);
  if (words[1] == ::OWN && ::switched(words[2])) {
    VIEWS::owned(words[2] == ::ON);
    return VIEWS::settings(session);
  }
  if (words[1] == ::SHADE && (words[2] == ::NIGHT || words[2] == ::DAY)) {
    ::dress(words[2] == ::NIGHT ? GUI::DARK : GUI::LIGHT);
    return session.print("shading " + words[2]);
  }
  session.print(::USAGE);
}
