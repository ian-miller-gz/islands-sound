// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

namespace SOUND::VIEWS::RIG {

struct Reading {
  Flag read = false;
  Float value = 0.0f;
  Flag held = false;
};

auto reading(const AUDIO::PLUGIN::Control &published, const String &run)
  -> Reading;

auto suffixed(
  const AUDIO::PLUGIN::Control &published, Float number, const String &suffix,
  Float &value) -> Flag;

auto refused(
  const AUDIO::PLUGIN::Control &published, const String &run,
  const Reading &reading) -> String;

}  // namespace SOUND::VIEWS::RIG
