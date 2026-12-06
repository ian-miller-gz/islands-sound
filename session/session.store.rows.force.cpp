// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../kind.hpp"
#include "session.store.span.hpp"

using namespace SOUND;

auto SOUND::SESSION::forced(
  const ARRANGEMENT::TRACK::Lane &lane, const String &lead) -> String {
  if (lane.kind != KIND::NOTES || lane.force.mode == Force::WRITTEN) return {};
  return std::format(
    "{}{} {} {}\n", lead, FORCED, lane.force.mode, lane.force.amount);
}

void SOUND::SESSION::force(
  std::istringstream &line, ARRANGEMENT::TRACK::Lane &lane) {
  Force read;
  line >> read.mode >> read.amount;
  lane.force = ranged(read) ? read : Force{};
}
