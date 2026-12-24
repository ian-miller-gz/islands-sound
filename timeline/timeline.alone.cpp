// SPDX-License-Identifier: AGPL-3.0-or-later
#include "timeline.alone.hpp"

#include <algorithm>

namespace {
using namespace SOUND;

Vector<TIMELINE::Placed> chosen;

}  // namespace

void SOUND::TIMELINE::alone(const Vector<Placed> &clips) { ::chosen = clips; }

auto SOUND::TIMELINE::sounds(const Placed &clip) -> Flag {
  return ::chosen.empty() || std::ranges::contains(::chosen, clip);
}
