// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.windows.hpp"

namespace {
using namespace SOUND;

Whole stood = VIEWS::WINDOWS::HOME;

}  // namespace

auto SOUND::VIEWS::WINDOWS::current() -> Whole { return ::stood; }

SOUND::VIEWS::WINDOWS::Stand::Stand(Whole window) : before(::stood) {
  ::stood = window;
}

SOUND::VIEWS::WINDOWS::Stand::~Stand() { ::stood = before; }
