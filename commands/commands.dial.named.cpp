// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>
#include <cstdlib>

#include "../graph.hpp"
#include "commands.dial.hpp"

namespace {
using namespace SOUND;

constexpr Char GAP = ' ';
constexpr Whole NODE = 1, BARE = 4;
constexpr Integer DECIMAL = 10;

auto same(Char one, Char two) -> Flag {
  return std::tolower(static_cast<unsigned char>(one)) ==
         std::tolower(static_cast<unsigned char>(two));
}

}  // namespace

auto SOUND::COMMANDS::DIAL::parameter(const Vector<String> &arguments)
  -> Whole {
  String title;
  for (Whole at = ::NODE + 1; at + 1 < arguments.size(); ++at)
    title += (title.empty() ? String() : String(1, ::GAP)) + arguments[at];
  Char *end = nullptr;
  const Whole index = std::strtoul(title.c_str(), &end, ::DECIMAL);
  if (arguments.size() == ::BARE && !title.empty() && *end == '\0')
    return index;
  const String &node = arguments[::NODE];
  for (Whole n = 0; n < GRAPH::INSTANCE::parameters(node); ++n)
    if (std::ranges::equal(GRAPH::INSTANCE::named(node, n), title, ::same))
      return n;
  return NONE;
}
