// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../pace.hpp"
#include "../transport.hpp"
#include "render.probe.hpp"
#include "render.voice.internal.hpp"

namespace SOUND::RENDER::PROBE {
namespace {

constexpr Float LEVEL = 0.6f;

THREADS::Shared<Flag> asked{false};
THREADS::Shared<Whole> opens{NONE};

void laid(AUDIO::Sample &sample, Float click) {
  const Float sum = Float(sample) + click * LEVEL * SCALE;
  sample = static_cast<AUDIO::Sample>(std::clamp(sum, -SCALE, SCALE - 1.0f));
}

}  // namespace
}  // namespace SOUND::RENDER::PROBE

void SOUND::RENDER::PROBE::ask() {
  PACE::CLICK::shaped(0);
  opens.store(NONE);
  asked.store(true);
}

auto SOUND::RENDER::PROBE::first() -> Whole { return opens.load(); }

void SOUND::RENDER::PROBE::clicked(
  AUDIO::Sample *into, Whole made, Whole run) {
  const Whole starts = TRANSPORT::made() - run;
  if (asked.exchange(false)) opens.store(starts);
  const Whole first = opens.load();
  if (first == NONE || starts >= first + PACE::CLICK::COUNT * PACE::CLICK::GAP)
    return;
  const Whole width = VOICE::width;
  for (Whole frame = 0; frame < run; ++frame) {
    const Float click =
      PACE::CLICK::shaped((starts + frame - first) % PACE::CLICK::GAP);
    for (Whole channel = 0; channel < CHANNELS; ++channel)
      laid(
        into[(made + frame) * width + std::min(VOICE::lane + channel, width - 1)],
        click);
  }
}
