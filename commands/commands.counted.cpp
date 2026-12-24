// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <format>

#include "../score.hpp"
#include "commands.counted.hpp"

auto SOUND::COMMANDS::counted(const String &token) -> Whole {
  Whole value = NONE;
  const char *end = token.data() + token.size();
  const std::from_chars_result read = std::from_chars(token.data(), end, value);
  return read.ec == std::errc() && read.ptr == end ? value : NONE;
}

auto SOUND::COMMANDS::numbered(
  SHELL::Session &session, Whole first, Whole seats) -> Flag {
  const Vector<String> &said = session.arguments;
  for (Whole at = first; at < std::min(first + seats, said.size()); ++at)
    if (counted(said[at]) == NONE) {
      session.print(
        std::format("{} refused: {} is no number", said.front(), said[at]));
      return false;
    }
  return true;
}
