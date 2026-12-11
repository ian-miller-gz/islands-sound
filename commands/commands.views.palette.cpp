// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.hpp"
#include "commands.offer.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "palette";
constexpr STRING::Hot HELP = "";

[[maybe_unused]] const Flag offered =
  COMMANDS::offer({{::NAME, ::HELP, VIEWS::TOOLS::state}});

}  // namespace
