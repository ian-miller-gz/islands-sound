// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string>
#include <island/midi.hpp>

#include "midiin.hpp"

auto SOUND::MIDIIN::said(Whole channel) -> String {
  return channel == 0 ? String(ANY) : std::to_string(channel);
}

auto SOUND::MIDIIN::listen(void *instance, const String &device, Whole)
  -> Flag {
  if (instance == nullptr || device.empty()) return false;
  if (std::ranges::none_of(MIDI::GET::devices(), [&](const MIDI::Device &row) {
        return row.name == device;
      }))
    return false;
  static_cast<Midiin *>(instance)->device = device;
  return true;
}
