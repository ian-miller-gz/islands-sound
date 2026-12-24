// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <format>
#include <functional>
#include <memory>
#include <utility>

#include <logger.hpp>
#include "../baton.hpp"
#include "scan.internal.hpp"

namespace {
using namespace SOUND;
using PLUGIN::SCAN::Report;

constexpr STRING::Hot CATEGORY = "~/sound/plugins";
constexpr STRING::Hot STALLED =
  "a plug-in folder does not answer; its scan is left behind and the library "
  "stays loaded until the program ends";
constexpr std::chrono::milliseconds GRACE{250};

struct Desk {
  Vector<String> own;
  Report answer;
  THREADS::Signal asked{THREADS::EMPTY};
  Baton free;
  PLUGIN::SCAN::Halt halted{false};
  THREADS::Worker worker;
};

std::unique_ptr<Desk> desk;
Flag held = false, walking = false, due = true;

void run(THREADS::Token token, Desk &own) {
  while (true) {
    own.asked.acquire();
    if (token.stop_requested()) return;
    own.answer = PLUGIN::SCAN::walk(own.own, own.halted);
    BATON::pass(own.free);
  }
}

auto idle() -> Flag {
  if (!::held) ::held = BATON::taken(::desk->free);
  return ::held;
}

auto returned() -> Flag {
  if (::held || BATON::wait(::desk->free, ::GRACE)) return true;
  if (PLUGIN::SCAN::pin()) return false;
  BATON::wait(::desk->free);
  return true;
}

void logged(const Report &report, Flag changed) {
  LOGGER::Category &logger = LOGGER::get(::CATEGORY);
  if (changed)
    for (const PLUGIN::SCAN::Found &one : report.found)
      logger.info(
        std::format(
          "found {} at {}{}", one.name, one.path,
          one.bundled ? " (bundle)" : ""));
  logger.info(
    std::format(
      "scan {}: {} roots, {} vst3", report.runs, report.roots.size(),
      report.found.size()));
}

void landed() {
  Report walked = std::exchange(::desk->answer, Report{});
  ::walking = false;
  if (::desk->halted.exchange(false)) return;
  const Flag changed = PLUGIN::SCAN::keep(std::move(walked));
  ::logged(PLUGIN::SCAN::kept(), changed);
}

void posted() {
  if (!::desk) ::desk = std::make_unique<Desk>();
  if (!::idle()) return;
  ::desk->own = PLUGIN::SCAN::own();
  if (!::desk->worker.joinable())
    ::desk->worker = THREADS::Worker(::run, std::ref(*::desk));
  ::held = false;
  ::due = false;
  ::walking = true;
  ::desk->asked.release();
}

}  // namespace

void SOUND::PLUGIN::SCAN::ask() {
  ::due = true;
  if (::walking) ::desk->halted.store(true);
}

auto SOUND::PLUGIN::SCAN::running() -> Flag { return ::due || ::walking; }

void SOUND::PLUGIN::SCAN::tend() {
  if (::walking && ::idle()) ::landed();
  if (::due && !::walking) ::posted();
}

void SOUND::PLUGIN::SCAN::close() {
  ::due = true;
  ::walking = false;
  if (!::desk) return;
  ::desk->halted.store(true);
  const Flag whole = ::returned();
  ::desk->worker.request_stop();
  ::desk->asked.release();
  if (whole) {
    ::desk.reset();
  } else {
    LOGGER::get(::CATEGORY).warn(::STALLED);
    [[maybe_unused]] Desk *left = ::desk.release();
  }
  ::held = false;
}
