// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "piano.face.hpp"
#include "piano.hands.hpp"
#include "piano.loudness.hpp"
#include "piano.notation.hpp"
#include "sheet/sheet.page.hpp"
#include "systems/systems.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ACT = "loudness";
constexpr STRING::Hot HELP =
  "reads the roll's velocity strip, or shows and hides it: loudness [on|off]";
constexpr STRING::Hot REFUSED = "loudness [on|off]";
constexpr STRING::Hot ON = "on";
constexpr STRING::Hot OFF = "off";
constexpr STRING::Hot NOTATION = "notation";
constexpr STRING::Hot DRAWN =
  "reads or sets note drawing: notation [grid|staff|percussion|kit]";
constexpr STRING::Hot DENSITY = "density";
constexpr STRING::Hot SPREAD =
  "reads or sets staff spacing: density [<factor>]";
constexpr STRING::Hot LAYOUT = "systems";
constexpr STRING::Hot LAID = "lists page systems: systems";
constexpr STRING::Hot SHEET = "sheet";
constexpr STRING::Hot WRITTEN = "lists notes as the page writes them: sheet";
constexpr STRING::Hot SYSTEM = "loudness system {}";
constexpr STRING::Hot CHOSEN = "chosen";
constexpr STRING::Hot CHOICE = "counts chosen notes, states span: chosen";

void loudness(SHELL::Session &session) {
  if (session.arguments.size() > 1) {
    const String &want = session.arguments[1];
    if (want != ::ON && want != ::OFF) return session.print(::REFUSED);
    VIEWS::ROLL::loudness(want == ::ON);
  }
  VIEWS::ROLL::loudness(session);
  if (!VIEWS::ROLL::SYSTEMS::GET::wrapped()) return;
  session.print(std::format(::SYSTEM, VIEWS::ROLL::LOUDNESS::GET::system()));
}

}  // namespace

auto SOUND::VIEWS::ROLL::words() -> Vector<SHELL::Command> {
  return {
    {::ACT, ::HELP, ::loudness},
    {::NOTATION, ::DRAWN, VIEWS::ROLL::draw},
    {::DENSITY, ::SPREAD, VIEWS::ROLL::density},
    {::LAYOUT, ::LAID, VIEWS::ROLL::SYSTEMS::systems},
    {::SHEET, ::WRITTEN, VIEWS::ROLL::SHEET::sheet},
    {::CHOSEN, ::CHOICE, VIEWS::ROLL::HANDS::span}};
}
