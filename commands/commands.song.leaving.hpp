// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../timeline.hpp"
#include "commands.song.internal.hpp"

namespace SOUND::COMMANDS::SONG {

struct Leaving {
  Whole track = NONE, lane = NONE;
  Flag drums = false, muted = false;
  MIDIFILE::Part part;
};

auto drummed(const String &plug) -> Flag;

auto leaving(const Vector<TIMELINE::Sounding> &notes) -> Vector<Leaving>;

void channelled(Vector<Leaving> &parts);

void governed(Vector<Leaving> &parts, const Vector<TIMELINE::Sent> &turns);

void kept(Vector<Turn> &turns, const Turn &turn);

void given(MIDIFILE::Part &part, const Address &address, Whole at, Float value);

void rested(Leaving &leaving);

}  // namespace SOUND::COMMANDS::SONG
