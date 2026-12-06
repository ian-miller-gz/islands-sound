// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include "params.map.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PICKUP = ".pickup";
constexpr auto LABELS = std::to_array<STRING::Hot>({"Jump", "Pickup"});

}  // namespace

void SOUND::VIEWS::RACK::picked(
  GUI::Handle page, const String &cell, const CONTROL::MAP::Binding &binding) {
  const String button = cell + ::PICKUP;
  const Flag on = binding.pickup != GUI::GET::clicked(page, button.c_str());
  if (on != binding.pickup) CONTROL::MAP::pick(binding.address, on);
  GUI::set(page, button.c_str(), GUI::Text{::LABELS[on]});
}
