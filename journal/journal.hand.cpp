// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <memory>
#include <utility>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::JOURNAL;

constexpr auto PATIENCE = std::chrono::milliseconds(100);

struct Hand {
  Whole number = 0;
  Sound sound;
};

THREADS::Signal ready{THREADS::EMPTY};
THREADS::Shared<Hand *> given{nullptr};
Whole opened = 0;

}  // namespace

auto SOUND::JOURNAL::numbered() -> Whole { return ++::opened; }

void SOUND::JOURNAL::handed(Sound &&sound, Whole number) {
  auto hand = std::make_unique<Hand>(number, std::move(sound));
  const std::unique_ptr<Hand> missed(::given.exchange(hand.release()));
  ::ready.release();
}

auto SOUND::JOURNAL::closed(Sound &sound) -> Flag {
  if (!::ready.try_acquire_for(::PATIENCE)) return false;
  const std::unique_ptr<Hand> hand(::given.exchange(nullptr));
  if (hand == nullptr || hand->number != ::opened) return false;
  sound = std::move(hand->sound);
  return true;
}
