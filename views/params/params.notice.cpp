// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "params.listen.hpp"

namespace {

String standing;
Flag fresh = false;

}  // namespace

void SOUND::VIEWS::RACK::note(const String &said) {
  ::standing = said;
  ::fresh = true;
}

void SOUND::VIEWS::RACK::aged(GUI::Handle page) {
  if (!std::exchange(::fresh, false) && GUI::GET::pressed(page))
    ::standing.clear();
}

auto SOUND::VIEWS::RACK::noted() -> const String & { return ::standing; }
