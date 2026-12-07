// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "render.voice.internal.hpp"

namespace SOUND::RENDER::LOAD {
namespace {

THREADS::Shared<Flag> asked{false};
THREADS::Shared<Whole> calls{0};
THREADS::Shared<Whole> late{0};
THREADS::Shared<Whole> worst{0};
THREADS::Shared<Whole> mean{0};

void cleared() {
  if (!asked.exchange(false)) return;
  calls.store(0);
  late.store(0);
  worst.store(0);
  mean.store(0);
}

auto averaged(Whole share, Whole first) -> Whole {
  if (first == 0) return share;
  const Integer held = Integer(mean.load());
  return Whole(held + (Integer(share) - held) / WEIGHT);
}

}  // namespace
}  // namespace SOUND::RENDER::LOAD

void SOUND::RENDER::LOAD::count(Whole spent, Whole frames) {
  cleared();
  if (frames == 0) return;
  const Whole share = spent * PARTS * RATE / (frames * NANO);
  if (share > LATE) late.fetch_add(1);
  worst.store(std::max(worst.load(), share));
  mean.store(averaged(share, calls.fetch_add(1)));
}

void SOUND::RENDER::LOAD::reset() { asked.store(true); }

auto SOUND::RENDER::LOAD::reading() -> Reading {
  return {calls.load(), late.load(), worst.load(), mean.load()};
}
