// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../counted.hpp"
#include "../graph.hpp"
#include "../transport.hpp"
#include "commands.offer.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "handoffs";
constexpr STRING::Hot HELP = "counts the hand-offs to the audio thread";
constexpr STRING::Hot LINE =
  "handoffs edited {} torn {} handed {} dropped {} taken {}";

void handoffs(SHELL::Session &session) {
  const GRAPH::FAULTS::Counts counts = GRAPH::FAULTS::read();
  session.print(std::format(
    ::LINE, counts.edited, TRANSPORT::relayed(), counts.handed,
    counts.dropped, counts.taken));
}

[[maybe_unused]] const Flag offered =
  COUNTED && COMMANDS::offer({{::NAME, ::HELP, ::handoffs}});

}  // namespace
