// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <utility>

#include "../baton.hpp"
#include "../journal.hpp"
#include "cache.internal.hpp"

namespace {
using namespace SOUND;
using CACHE::Act;
using CACHE::Bits;
using CACHE::Job;

constexpr std::chrono::milliseconds PATIENCE{2000};

struct Desk {
  Job job;
  THREADS::Signal asked{THREADS::EMPTY};
  Baton free;
  THREADS::Shared<Flag> halted{false};
  THREADS::Worker worker;
};

Desk desk;
Flag held = false;
Vector<Job> queue;
THREADS::Shared<Bits> bytes{0};

void run(THREADS::Token token) {
  while (true) {
    ::desk.asked.acquire();
    if (token.stop_requested()) return;
    CACHE::worked(::desk.job, ::desk.halted);
    ::desk.job = {};
    BATON::pass(::desk.free);
  }
}

auto idle() -> Flag { return ::held = ::held || BATON::taken(::desk.free); }

void put(Job job) {
  if (CACHE::home().empty()) return;
  if (job.act == Act::WRITE) job.run = JOURNAL::RUN::named();
  ::queue.push_back(std::move(job));
}

}  // namespace

auto SOUND::CACHE::counts() -> Counts & {
  static Counts counts;
  return counts;
}

void SOUND::CACHE::limit(Bits most) {
  ::bytes.store(most);
  counts().refused.store(false);
  survey();
}

void SOUND::CACHE::keep(const Key &key, const Samples &lanes) {
  if (GET::limit() != 0) ::put({.act = Act::WRITE, .key = key, .lanes = lanes});
}

void SOUND::CACHE::clear() {
  ::queue.clear();
  ::put({.act = Act::EMPTY});
}

void SOUND::CACHE::survey() { ::put({.act = Act::COUNT}); }

void SOUND::CACHE::tend() {
  if (::queue.empty() || !::idle()) return;
  ::desk.job = std::move(::queue.front());
  ::queue.erase(::queue.begin());
  if (!::desk.worker.joinable()) {
    ::desk.worker = THREADS::Worker(::run);
  }
  ::held = false;
  ::desk.asked.release();
}

void SOUND::CACHE::close() {
  ::queue.clear();
  if (!::desk.worker.joinable()) return;
  if (!::held && !BATON::wait(::desk.free, ::PATIENCE)) {
    ::desk.halted.store(true);
    BATON::wait(::desk.free);
  }
  ::desk.worker.request_stop();
  ::desk.asked.release();
  ::desk.worker.join();
  ::desk.worker = {};
  BATON::pass(::desk.free);
  ::desk.halted.store(false);
  ::held = false;
}

auto SOUND::CACHE::GET::limit() -> Bits { return ::bytes.load(); }
auto SOUND::CACHE::GET::used() -> Bits { return counts().used.load(); }
auto SOUND::CACHE::GET::files() -> Whole { return counts().files.load(); }
auto SOUND::CACHE::GET::read() -> Whole { return counts().read.load(); }
auto SOUND::CACHE::GET::written() -> Whole { return counts().written.load(); }
auto SOUND::CACHE::GET::busy() -> Flag { return !::queue.empty() || !::idle(); }
