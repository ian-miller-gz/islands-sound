// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <string_view>

#include "../gates.hpp"
#include "commands.fire.hpp"

namespace {
using namespace SOUND;

struct Op {
  STRING::Hot name;
  Flag (*judge)(Flag a, Flag b);
};

auto both(Flag a, Flag b) -> Flag { return a && b; }
auto either(Flag a, Flag b) -> Flag { return a || b; }
auto differ(Flag a, Flag b) -> Flag { return a != b; }
auto unboth(Flag a, Flag b) -> Flag { return !(a && b); }
auto neither(Flag a, Flag b) -> Flag { return !(a || b); }
auto agree(Flag a, Flag b) -> Flag { return a == b; }
auto invert(Flag a, Flag) -> Flag { return !a; }

constexpr Op OPS[] = {{"and", ::both},    {"or", ::either},   {"xor", ::differ},
                      {"nand", ::unboth}, {"nor", ::neither}, {"xnor", ::agree},
                      {"not", ::invert}};

consteval auto matched() -> Flag {
  if (std::size(::OPS) != GATES::COUNT) return false;
  for (Whole at = 0; at < GATES::COUNT; ++at)
    if (std::string_view(::OPS[at].name) != GATES::OPS[at]) return false;
  return true;
}

static_assert(::matched());

}  // namespace

auto SOUND::COMMANDS::GATED::judge(Whole op, Flag a, Flag b) -> Flag {
  return ::OPS[std::min(op, GATES::COUNT - 1)].judge(a, b);
}

auto SOUND::COMMANDS::GATED::op(const String &node) -> Whole {
  const Float step =
    COMMANDS::sounded({.node = node, .parameter = GATES::OP}).value;
  return std::min<Whole>(std::lround(std::max(step, 0.0f)), GATES::COUNT - 1);
}
