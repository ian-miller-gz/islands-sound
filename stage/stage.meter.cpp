// SPDX-License-Identifier: AGPL-3.0-or-later
#include "stage.internal.hpp"

namespace {
using namespace SOUND;

void raised(THREADS::Shared<Float> &held, Float peak) {
  Float stood = held.load(std::memory_order_relaxed);
  while (peak > stood &&
         !held.compare_exchange_weak(stood, peak, std::memory_order_relaxed)) {
  }
}

}  // namespace

void SOUND::STAGE::noted(void *instance, const Peak &peak) {
  if (instance == nullptr) return;
  Level &level = *static_cast<Level *>(instance);
  ::raised(level.peaks[0], peak.left);
  ::raised(level.peaks[1], peak.right);
}

auto SOUND::STAGE::metered(void *instance) -> Peak {
  if (instance == nullptr) return {};
  Level &level = *static_cast<Level *>(instance);
  return {level.peaks[0].exchange(0.0f), level.peaks[1].exchange(0.0f)};
}
