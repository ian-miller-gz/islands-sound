// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.why.hpp"

#include <iterator>

#include "../text.hpp"
#include "../transport.hpp"
#include "views.ask.hpp"
#include "views.why.shown.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Cause;

constexpr STRING::Hot WHOSE = "why";
constexpr STRING::Hot HEAD = "ask.why.head";
constexpr STRING::Hot MEASURING = "why.measuring";
constexpr STRING::Hot STRETCHING = "told.stretching";
constexpr STRING::Hot MEASURES = "ask.why.measure";
constexpr STRING::Hot CLOSES = "ask.why.close";
constexpr STRING::Hot MENDS[] = {
  "",
  "ask.why.unmute",
  "ask.why.unsolo",
  "ask.why.engage",
  "ask.why.engage",
  "ask.why.listen",
  "ask.why.connect",
  "ask.why.raise"};
constexpr STRING::Hot SHOWS[] = {
  "",
  "ask.why.clip",
  "ask.why.track",
  "ask.why.device",
  "ask.why.automation",
  "ask.why.settings"};
static_assert(std::size(MENDS) == DIAGNOSIS::REPAIRS);
static_assert(std::size(SHOWS) == DIAGNOSIS::PLACES);

using Door = void (*)(const Cause &cause);

Flag up = false, waiting = false, measuring = false, stretching = false;
Vector<Door> doors;

void mended(const Cause &) {
  DIAGNOSIS::mend();
  ::up = true;
}

void measured(const Cause &) {
  TRANSPORT::stop();
  ::waiting = ::up = true;
}

void closed(const Cause &) {}

auto gone() -> Flag {
  return !VIEWS::ASK::claimed(::WHOSE) ||
         (!DIAGNOSIS::running() && *DIAGNOSIS::found().key == '\0');
}

auto said() -> String {
  const Cause &cause = DIAGNOSIS::found();
  if (!DIAGNOSIS::running()) return TEXT::fill(cause.key, cause.said);
  return TEXT::get(DIAGNOSIS::awaiting() ? ::STRETCHING : ::MEASURING);
}

void laid() {
  const Cause &cause = DIAGNOSIS::found();
  Vector<String> keys;
  ::measuring = DIAGNOSIS::running();
  ::stretching = DIAGNOSIS::awaiting();
  ::doors.clear();
  const auto add = [&](STRING::Hot key, Door door) {
    keys.push_back(key);
    ::doors.push_back(door);
  };
  if (cause.repair != DIAGNOSIS::NOTHING) add(::MENDS[cause.repair], ::mended);
  if (cause.rolling) add(::MEASURES, ::measured);
  if (cause.place != DIAGNOSIS::NOWHERE)
    add(::SHOWS[cause.place], VIEWS::WHY::show);
  add(::CLOSES, ::closed);
  VIEWS::ASK::raise(
    ::WHOSE, {TEXT::fill(::HEAD, DIAGNOSIS::about()), ::said(), keys});
}

}  // namespace

void SOUND::VIEWS::WHY::raise(const DIAGNOSIS::Subject &subject) {
  DIAGNOSIS::ask(subject);
  ::up = *DIAGNOSIS::found().key != '\0' || DIAGNOSIS::running();
  if (::up) ::laid();
}

void SOUND::VIEWS::WHY::frame() {
  if (::up && ::gone()) {
    ::up = ::waiting = false;
    ASK::lower(::WHOSE);
    if (DIAGNOSIS::awaiting()) DIAGNOSIS::close();
  }
  if (!::up) return;
  if (::waiting && !TRANSPORT::marker().playing) {
    ::waiting = false;
    DIAGNOSIS::ask();
    return ::laid();
  }
  if (
    ::measuring != DIAGNOSIS::running() ||
    ::stretching != DIAGNOSIS::awaiting())
    return ::laid();
  const Whole door = ASK::taken(::WHOSE);
  if (door >= ::doors.size()) return;
  ::up = false;
  const Cause cause = DIAGNOSIS::found();
  ::doors[door](cause);
  if (::up && !::waiting) return ::laid();
  if (!::up) DIAGNOSIS::close();
}
