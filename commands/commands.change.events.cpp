// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <sstream>

#include "../inventory.hpp"
#include "commands.events.hpp"

namespace {
using namespace SOUND;

struct Place {
  Whole stock = NONE, at = 0;
};

auto placed(const Change &change) -> Place {
  Place place;
  std::istringstream(change.at) >> place.stock >> place.at;
  return place;
}

auto kind(const String &name) -> Whole {
  const auto found = std::ranges::find(EVENT::NAMES, name);
  return found == std::end(EVENT::NAMES)
           ? NONE
           : Whole(found - std::begin(EVENT::NAMES));
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::evented(const Change &change) -> String {
  const Place place = ::placed(change);
  const Event *event = INVENTORY::cued(place.stock, place.at);
  return event == nullptr
           ? String()
           : std::format("{} {}", EVENT::NAMES[event->kind], event->text);
}

auto SOUND::COMMANDS::CHANGE::evented(const Change &change, const String &value)
  -> Flag {
  const Place place = ::placed(change);
  if (value.empty()) return INVENTORY::uncue(place.stock, place.at);
  std::istringstream spoken(value);
  String name, text;
  spoken >> name;
  std::getline(spoken >> std::ws, text);
  const Whole kind = ::kind(name);
  return kind != NONE &&
         INVENTORY::cue(
           place.stock, {.at = place.at, .kind = kind, .text = text});
}
