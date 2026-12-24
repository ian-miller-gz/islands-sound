// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../views.keys.hpp"
#include "developer.node.hpp"
#include "developer.panel.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
using INPUT::KEYS::Event;

constexpr VIEWS::Chord BACK = {.code = 'Z', .control = true};
constexpr VIEWS::Chord AGAIN = {.code = 'Y', .control = true};
constexpr VIEWS::Chord FORTH = {.code = 'Z', .control = true, .shift = true};
constexpr Float STEP = 1.0f, LEAP = 10.0f;

struct Arrow {
  INPUT::KEYS::Action action = INPUT::KEYS::TEXT;
  GUI::Position by;
};

constexpr Arrow ARROWS[] = {
  {INPUT::KEYS::LEFT, {-::STEP, 0.0f}},
  {INPUT::KEYS::RIGHT, {::STEP, 0.0f}},
  {INPUT::KEYS::UP, {0.0f, -::STEP}},
  {INPUT::KEYS::DOWN, {0.0f, ::STEP}}};

constexpr STRING::Hot DIAL = "dial";

Flag typing = false;
String reached;

auto nudged(const Event &key) -> Flag {
  if (DEVELOPER::chosen().id.empty() || key.control || key.alt) return false;
  for (const Arrow &arrow : ::ARROWS) {
    if (arrow.action != key.action) continue;
    const Float by = key.shift ? ::LEAP : ::STEP;
    DEVELOPER::NODE::shift(arrow.by.x * by, arrow.by.y * by);
    PROPOSALS::settle();
    return true;
  }
  return false;
}

auto undone(const Event &key) -> Flag {
  const Flag again =
    VIEWS::matched(::AGAIN, key) || VIEWS::matched(::FORTH, key);
  if (!again && !VIEWS::matched(::BACK, key)) return false;
  if (again)
    PROPOSALS::redo();
  else
    PROPOSALS::undo();
  return true;
}

auto escaped(const Event &key) -> Flag {
  if (key.action != INPUT::KEYS::TEXT || key.codepoint != INPUT::KEYS::ESCAPE)
    return false;
  if (::typing) return true;
  const Flag picking = DEVELOPER::PICK::latched();
  DEVELOPER::PICK::latch(false);
  if (!picking && DEVELOPER::chosen().id.empty()) return false;
  if (!picking) DEVELOPER::choose({});
  return true;
}

void reseat(GUI::Handle panel) {
  const String cell = GUI::GET::editing(panel);
  const Flag come = std::exchange(::reached, cell) != cell;
  if (cell.empty() || GUI::GET::seated(panel) || GUI::GET::held(panel)) return;
  if (GUI::GET::entry(panel, cell.c_str()).kind != ::DIAL) return;
  GUI::edit(panel, come ? cell.c_str() : "");
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::unclaimed() -> INPUT::KEYS::Event {
  const Event key = GUI::GET::keyed(panel());
  return ::undone(key) || ::escaped(key) || ::nudged(key) ? Event{} : key;
}

void SOUND::VIEWS::DEVELOPER::PANEL::keys() {
  const GUI::Handle panel = DEVELOPER::panel();
  ::undone(GUI::GET::passed(panel));
  ::reseat(panel);
  ::typing = GUI::GET::seated(panel);
}
