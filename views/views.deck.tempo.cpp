// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <cctype>
#include <cstdlib>
#include <format>
#include <utility>

#include "../commands.hpp"
#include "../history.hpp"
#include "../transport.hpp"
#include "views.changes.hpp"
#include "views.deck.tempo.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PACE = "deck.tempo";
constexpr Whole SMOOTH = 0;
constexpr char POINT = '.';
constexpr Float GRAIN = 0.0005f;

Flag dialling = false, turned = false;
Whole row = 0;

auto standing() -> Tempo {
  return TRANSPORT::tempo(TRANSPORT::pulsed(TRANSPORT::marker().position));
}

auto spoken(Float tempo) -> String {
  const String tenths = std::format("{:.1f}", tempo);
  if (std::abs(std::strtof(tenths.c_str(), nullptr) - tempo) < ::GRAIN)
    return tenths;
  String run = std::format("{:.3f}", tempo);
  while (run.back() == '0') run.pop_back();
  return run;
}

auto numbered(const String &run) -> String {
  String kept;
  for (const char letter : run)
    if (
      std::isdigit(static_cast<unsigned char>(letter)) != 0 ||
      (letter == ::POINT && !kept.contains(::POINT)))
      kept += letter;
  return kept;
}

void filtered(GUI::Handle page) {
  if (!GUI::GET::edited(page, ::PACE)) return;
  const String run = GUI::GET::text(page, ::PACE);
  const String kept = ::numbered(run);
  if (kept == run) return;
  const GUI::Caret caret = GUI::GET::caret(page, ::PACE);
  const Whole at = ::numbered(run.substr(0, caret.at)).size();
  GUI::set(page, ::PACE, GUI::Text{kept});
  GUI::set(page, ::PACE, GUI::Caret{.at = at, .from = at});
}

void turn(Float tempo) {
  if (!::dialling) {
    HISTORY::begin();
    ::row = ::standing().at;
  }
  ::dialling = ::turned = true;
  COMMANDS::paced(::row, tempo);
}

void settled(GUI::Handle page) {
  if (!::dialling || GUI::GET::held(page)) return;
  HISTORY::end();
  ::dialling = false;
}

auto taken(GUI::Handle page) -> Flag {
  if (GUI::GET::dialled(page, ::PACE)) {
    ::turn(GUI::GET::value(page, ::PACE));
    return true;
  }
  if (!GUI::GET::committed(page, ::PACE)) return false;
  const String run = GUI::GET::text(page, ::PACE);
  if (run.empty()) return false;
  const Float tempo = std::strtof(run.c_str(), nullptr);
  COMMANDS::paced(::standing().at, VIEWS::CHANGES::bounded(tempo));
  return true;
}

void shown(GUI::Handle page) {
  GUI::set(
    page, ::PACE,
    GUI::Dial{
      TRANSPORT::SLOWEST, TRANSPORT::FASTEST, TEMPO, ::SMOOTH,
      GUI::Dial::DIAL});
  const Flag seated =
    GUI::GET::editing(page) == ::PACE && GUI::GET::seated(page);
  if (seated && !std::exchange(::turned, false)) return;
  ::turned = false;
  const String run = ::spoken(::standing().tempo);
  GUI::set(page, ::PACE, GUI::Text{run});
  GUI::set(page, ::PACE, GUI::Value{::standing().tempo});
  if (seated) GUI::set(page, ::PACE, GUI::Caret{.at = run.size(), .from = 0});
}

}  // namespace

void SOUND::VIEWS::DECK::tempo(GUI::Handle page) {
  ::filtered(page);
  ::taken(page);
  ::settled(page);
  ::shown(page);
}
