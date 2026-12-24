// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "piano.notes.hpp"

namespace SOUND::VIEWS::ROLL {

struct Loose {
  Whole pitch = 0, at = 0, length = 0;
  Float velocity = 0.0f;
  Whole track = NONE;
};

void copy(GUI::Handle page);
void cut(GUI::Handle page);
void paste(GUI::Handle page);
void centred(GUI::Handle page, Vector<Loose> &notes);

auto loose() -> const Vector<Loose> &;
void loosed(Vector<Pip> &wanted);

struct Fallen {
  Whole slot = NONE, at = 0, pitch = 0;
};

auto land(GUI::Handle page, const Vector<Fallen> &fallen) -> Vector<Pip>;

void stretched(Whole slot, Whole length);
void discard(const Vector<Whole> &slots);

}  // namespace SOUND::VIEWS::ROLL
