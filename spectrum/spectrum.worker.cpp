// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../baton.hpp"
#include "spectrum.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::SPECTRUM;

struct Desk {
  Job job;
  Picture answer;
  THREADS::Signal asked{THREADS::EMPTY};
  Baton free;
  THREADS::Worker worker;
};

Desk desk;
Flag held = false;

void run(THREADS::Token token) {
  while (true) {
    ::desk.asked.acquire();
    if (token.stop_requested()) return;
    ::desk.answer =
      picture(::desk.job.folded, ::desk.job.settings, ::desk.job.bands);
    BATON::pass(::desk.free);
  }
}

}  // namespace

void SOUND::SPECTRUM::open() {
  if (::desk.worker.joinable()) return;
  ::desk.worker = THREADS::Worker(::run);
}

void SOUND::SPECTRUM::close() {
  if (!::desk.worker.joinable()) return;
  if (!::held) BATON::wait(::desk.free);
  ::held = true;
  ::desk.worker.request_stop();
  ::desk.asked.release();
  ::desk.worker.join();
  ::desk.job = {};
  ::desk.answer = {};
  BATON::pass(::desk.free);
  ::held = false;
}

auto SOUND::SPECTRUM::DESK::idle() -> Flag {
  if (!::held) ::held = BATON::taken(::desk.free);
  return ::held;
}

auto SOUND::SPECTRUM::DESK::take() -> Picture {
  return std::exchange(::desk.answer, Picture{});
}

void SOUND::SPECTRUM::DESK::post(Job &&job) {
  ::desk.job = std::move(job);
  ::held = false;
  ::desk.asked.release();
}
