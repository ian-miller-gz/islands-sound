// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/midi.hpp>

#include "../history.hpp"

namespace SOUND::COMMANDS {

constexpr STRING::Hot ADMIT = "admit";

struct Edged {
  Whole kind = NONE;
  AUDIO::PLUGIN::Event edge;
};

auto edged(const MIDI::Message &message) -> Edged;
auto deliver() -> Vector<Whole>;
auto channel(const String &node) -> Whole;
auto feed(const String &node, const String &root, const Vector<Whole> &lanes)
  -> Edit;
void readmit(const Edit &edit, Flag standing);

auto joined(const Wire &wire) -> STRING::Hot;

auto parted(const Vector<Wire> &wires) -> Flag;

}  // namespace SOUND::COMMANDS
