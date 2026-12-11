// SPDX-License-Identifier: AGPL-3.0-or-later
#include "signals.panel.hpp"

namespace {
using namespace SOUND;

struct Held {
  Float snap = VIEWS::SIGNALS::KEPT::BEAT;
};

VIEWS::Sided<Held> held;
VIEWS::WINDOWS::Each<VIEWS::TOOLS::Shown> shown;

}  // namespace

auto SOUND::VIEWS::SIGNALS::KEPT::snap() -> Float { return ::held().snap; }

void SOUND::VIEWS::SIGNALS::KEPT::sync(GUI::Handle page) {
  TOOLS::sync(page, SNAP, ::held().snap, ::shown());
}

void SOUND::VIEWS::SIGNALS::KEPT::forget() { ::shown().known = false; }
