// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "piano.doors.hpp"
#include "piano.internal.hpp"
#include "piano.notation.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LINE = "bench notation {} map {}";
constexpr STRING::Hot APART = " ";

auto joined(const Vector<String> &names) -> String {
  String said;
  for (const String &name : names) said += (said.empty() ? "" : ::APART) + name;
  return said.empty() ? String(VIEWS::ROLL::ABSENT) : said;
}

}  // namespace

void SOUND::VIEWS::ROLL::notate(SHELL::Session &session) {
  session.print(
    std::format(::LINE, NOTATIONS[GET::notation()], ::joined(GET::mapped())));
  present(session);
}

void SOUND::VIEWS::ROLL::doors(SHELL::Session &session) {
  const GUI::Handle page = TOOLS::page();
  notate(session);
  if (GET::notation() != TONAL) return;
  session.print(
    std::format(
      "bench key {} {}", String(GUI::GET::text(page, VIEWS::ROLL::TONIC)),
      String(GUI::GET::text(page, VIEWS::ROLL::SCALE))));
}
