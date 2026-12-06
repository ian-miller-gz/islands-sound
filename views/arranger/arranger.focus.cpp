// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.split.hpp"
#include "arranger.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot HEADS[] = {
  "arrangement", "lane", "piano", "signals", "wave"};

}  // namespace

auto SOUND::VIEWS::ARRANGER::own() -> Flag {
  for (const STRING::Hot head : ::HEADS) SPLIT::owned(head, NAME);
  return true;
}
