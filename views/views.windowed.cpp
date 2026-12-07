// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../text.hpp"
#include "views.internal.hpp"
#include "views.tooltips.hpp"
#include "views.split.regions.hpp"
#include "views.windows.internal.hpp"

namespace {
using namespace SOUND;

Whole stood = VIEWS::WINDOWS::HOME;

}  // namespace

auto SOUND::VIEWS::WINDOWS::current() -> Whole { return ::stood; }

SOUND::VIEWS::WINDOWS::Stand::Stand(Whole window) : before(::stood) {
  ::stood = window;
}

SOUND::VIEWS::WINDOWS::Stand::~Stand() { ::stood = before; }

void SOUND::VIEWS::WINDOWS::lay() {
  for (Whole window = 0; window < COUNT; ++window) {
    const Stand stand(window);
    if (TEXT::lay(sheet())) TOOLTIPS::lay(sheet());
    if (TEXT::lay(SPLIT::second())) TOOLTIPS::lay(SPLIT::second());
  }
}
