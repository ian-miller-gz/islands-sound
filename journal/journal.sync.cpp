// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.internal.hpp"

namespace {
using namespace SOUND;

struct Syncer {
  THREADS::Signal asked{THREADS::EMPTY}, free{THREADS::READY};
  THREADS::Shared<JOURNAL::DISK::Handle> handle{JOURNAL::DISK::NONE};
  THREADS::Worker worker;
};

Syncer syncer;

void synced(const THREADS::Token &token) {
  while (true) {
    ::syncer.asked.acquire();
    if (token.stop_requested()) return;
    JOURNAL::DISK::sync(::syncer.handle.load());
    ::syncer.free.release();
  }
}

}  // namespace

void SOUND::JOURNAL::SYNC::stand() {
  if (!::syncer.worker.joinable()) ::syncer.worker = THREADS::Worker(::synced);
}

void SOUND::JOURNAL::SYNC::ask(DISK::Handle handle) {
  if (handle == DISK::NONE || !::syncer.free.try_acquire()) return;
  ::syncer.handle.store(handle);
  ::syncer.asked.release();
}

void SOUND::JOURNAL::SYNC::settle() {
  ::syncer.free.acquire();
  ::syncer.free.release();
}

auto SOUND::JOURNAL::secure(const String &path) -> Flag {
  return DISK::secured(path);
}

void SOUND::JOURNAL::SYNC::shut() {
  if (!::syncer.worker.joinable()) return;
  settle();
  ::syncer.worker.request_stop();
  ::syncer.asked.release();
  ::syncer.worker.join();
  while (::syncer.asked.try_acquire()) {
  }
}
