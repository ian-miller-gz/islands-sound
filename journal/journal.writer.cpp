// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.internal.hpp"

namespace {
using namespace SOUND;

constexpr auto PERIOD = std::chrono::milliseconds(50);

struct Writer {
  THREADS::Signal wake{THREADS::EMPTY};
  THREADS::Shared<Flag> woken{false};
  THREADS::Worker worker;
  JOURNAL::Work work;
};

Writer writer;

void ran(const THREADS::Token &token) {
  while (!token.stop_requested()) {
    static_cast<void>(::writer.wake.try_acquire_for(::PERIOD));
    ::writer.woken.store(false);
    JOURNAL::turned(::writer.work, false);
  }
}

}  // namespace

void SOUND::JOURNAL::stand() {
  if (::writer.worker.joinable()) return;
  sized();
  SYNC::stand();
  ::writer.worker = THREADS::Worker(::ran);
}

void SOUND::JOURNAL::urge() {
  if (!::writer.woken.exchange(true)) ::writer.wake.release();
}

void SOUND::JOURNAL::shut() {
  if (!::writer.worker.joinable()) return;
  ::writer.worker.request_stop();
  urge();
  ::writer.worker.join();
  turned(::writer.work, true);
  left(::writer.work);
  SYNC::shut();
}
