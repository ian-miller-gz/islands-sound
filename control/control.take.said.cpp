// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <sstream>

#include "control.take.hpp"

auto SOUND::CONTROL::TAKE::said(const Entry &entry) -> String {
  return std::format(
    "{} {} {} {} {} {}", entry.kind, entry.seat, entry.number, entry.at,
    entry.value, entry.node);
}

auto SOUND::CONTROL::TAKE::read(const String &line) -> Entry {
  Entry entry;
  std::istringstream said(line);
  said >> entry.kind >> entry.seat >> entry.number >> entry.at >> entry.value >>
    entry.node;
  return entry;
}

auto SOUND::CONTROL::TAKE::headed(const Take &take) -> String {
  String head = std::format("{}", take.lead);
  for (const Seat &seat : take.seats)
    head += std::format(
      "\n{} {} {} {} {}", seat.track, seat.lane, seat.kind, seat.source,
      seat.root);
  return head;
}
