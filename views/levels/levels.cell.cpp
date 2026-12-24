// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../stage.hpp"
#include "../rig/rig.hpp"
#include "levels.internal.hpp"

namespace {
using namespace SOUND;
namespace LEVELS = SOUND::VIEWS::LEVELS;
namespace RIG = SOUND::VIEWS::RIG;

constexpr STRING::Hot KNOB = "knob";
constexpr STRING::Hot HEARING = "hearing";
constexpr STRING::Hot OVERRULED = "overruled";
constexpr STRING::Hot SCRIPTED = "scripted";

auto dress(const Address &address) -> STRING::Hot {
  if (CONTROL::same(CONTROL::MAP::listening(), address)) return ::HEARING;
  if (CONTROL::overridden(address)) return ::OVERRULED;
  return CONTROL::SCRIPT::holding(address) ? ::SCRIPTED : ::KNOB;
}

auto said(const Address &address) -> String {
  return STAGE::spoken(address.parameter, LEVELS::value(address));
}

}  // namespace

void SOUND::VIEWS::LEVELS::cell(
  GUI::Handle page, const String &id, const Address &address, Flag knob) {
  const AUDIO::PLUGIN::Control published = described(address);
  offer(id, address, id);
  GUI::Dial worn = RIG::dressed(page, published);
  if (!knob) worn.graphic = GUI::Dial::NONE;
  GUI::set(page, id.c_str(), worn);
  GUI::set(page, id.c_str(), GUI::Style{::dress(address)});
  typed(page, id, address);
  if (GUI::GET::dialled(page, id.c_str())) {
    const Float held = GUI::GET::value(page, id.c_str());
    const Flag rested = RIG::rested(page, id);
    (rested ? put : turn)(address, RIG::read(published, held));
    if (RIG::typing(page, id)) RIG::fill(page, id, ::said(address));
    return;
  }
  const Float stands = value(address);
  RIG::stand(page, id, published, stands);
  if (RIG::typing(page, id)) return;
  const String said = STAGE::spoken(address.parameter, stands);
  GUI::set(page, id.c_str(), GUI::Text{said});
}
