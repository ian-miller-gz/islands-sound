// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <iterator>

#include "../diagnosis.hpp"
#include "../graph.hpp"
#include "../text.hpp"
#include "commands.counted.hpp"
#include "commands.offer.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "diagnose";
constexpr STRING::Hot HELP =
  "says why a track, a lane, a clip or a device cannot be heard";
constexpr STRING::Hot RUNNING = "diagnose measuring";
constexpr STRING::Hot EMPTY = "diagnose none";
constexpr STRING::Hot LINE = "diagnose {} repair {} place {}: {}";
constexpr STRING::Hot REFUSED = "diagnose refused {}";
constexpr STRING::Hot REPAIRED[] = {"none",  "unmute", "unsolo",  "engage",
                                    "admit", "listen", "connect", "raise"};
constexpr STRING::Hot PLACED[] = {"none",   "clip",       "track",
                                  "device", "automation", "settings"};
static_assert(std::size(REPAIRED) == DIAGNOSIS::REPAIRS);
static_assert(std::size(PLACED) == DIAGNOSIS::PLACES);
constexpr Whole SEATS = 3;

void stated(SHELL::Session &session) {
  const DIAGNOSIS::Cause &cause = DIAGNOSIS::found();
  if (DIAGNOSIS::running()) return session.print(::RUNNING);
  if (*cause.key == '\0') return session.print(::EMPTY);
  session.print(
    std::format(
      ::LINE, cause.key, ::REPAIRED[cause.repair], ::PLACED[cause.place],
      TEXT::fill(cause.key, cause.said)));
}

void diagnose(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < 2) return ::stated(session);
  DIAGNOSIS::Subject subject;
  if (GRAPH::at(said[1]) != NONE) {
    subject.node = said[1];
  } else {
    Whole *seats[] = {&subject.track, &subject.lane, &subject.placement};
    for (Whole at = 0; at < ::SEATS && at + 1 < said.size(); ++at)
      if ((*seats[at] = COMMANDS::counted(said[at + 1])) == NONE)
        return session.print(std::format(::REFUSED, said[at + 1]));
  }
  DIAGNOSIS::ask(subject);
  ::stated(session);
}

[[maybe_unused]] const Flag offered =
  COMMANDS::offer({{::NAME, ::HELP, ::diagnose}});

}  // namespace
