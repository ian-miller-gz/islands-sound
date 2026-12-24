// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "../../commands.hpp"
#include "../../graph.hpp"
#include "../../transport.hpp"
#include "params.paced.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;
namespace RIG = SOUND::VIEWS::RIG;

constexpr STRING::Hot PLAIN = "followed";
constexpr STRING::Hot HELD = "rig.paced.hint";
constexpr STRING::Hot CHOICE = "rig.follow.hint";
constexpr STRING::Hot DOORS[] = {RIG::ARMED,  RIG::BOUND,  RIG::RESTORED,
                                 RIG::SET,    RIG::WARNED, RIG::STEPPED,
                                 RACK::MARKED};
constexpr Float HALF = 0.5f;

auto stated(const RACK::Row &row) -> PLUGIN::Pace {
  const PLUGIN::Offer *offer = GRAPH::offered(row.node);
  return offer == nullptr ? PLUGIN::Pace{} : offer->pace;
}

auto tempo() -> Float {
  return TRANSPORT::paced(TRANSPORT::pulsed(TRANSPORT::marker().position));
}

void spent(GUI::Handle page, const String &dial) {
  GUI::GET::dialled(page, dial.c_str());
  if (String(GUI::GET::editing(page)) == dial) GUI::edit(page, "");
}

}  // namespace

auto SOUND::VIEWS::RACK::paced(const Row &row) -> Flag {
  const PLUGIN::Pace pace = ::stated(row);
  if (pace.follow == PLUGIN::NOTHING || row.parameter != pace.tempo)
    return false;
  const Address follow = {.node = row.node, .parameter = pace.follow};
  return COMMANDS::sounded(follow, VIEWS::instant()).value > ::HALF;
}

auto SOUND::VIEWS::RACK::spoken(const AUDIO::PLUGIN::Control &published)
  -> String {
  return RIG::worded(published, ::tempo());
}

void SOUND::VIEWS::RACK::pace(
  GUI::Handle page, const String &cell, const Standing &standing) {
  const String dial = cell + "." + DIALLED;
  ::spent(page, dial);
  for (STRING::Hot door : ::DOORS)
    GUI::set(page, (cell + "." + door).c_str(), GUI::Visibility{false});
  GUI::Dial plain = RIG::dressed(page, standing.published);
  plain.graphic = GUI::Dial::NONE;
  GUI::set(page, dial.c_str(), plain);
  GUI::set(page, dial.c_str(), GUI::Style{::PLAIN});
  GUI::set(page, dial.c_str(), GUI::Value{::tempo()});
  GUI::set(page, dial.c_str(), GUI::Text{standing.said});
  GUI::TIP::note(page, dial.c_str(), GUI::GET::text(page, ::HELD));
}

void SOUND::VIEWS::RACK::follows(
  GUI::Handle page, const String &cell, const Row &row) {
  if (row.parameter != ::stated(row).follow) return;
  const String dial = cell + "." + DIALLED;
  GUI::TIP::note(page, dial.c_str(), GUI::GET::text(page, ::CHOICE));
}
