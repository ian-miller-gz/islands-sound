// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>

#include "../commands.hpp"
#include "../stage.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Cause;

auto nothing(const Cause &) -> Flag { return false; }

auto unmuted(const Cause &found) -> Flag {
  return COMMANDS::muted(found.at.track, found.at.lane, false);
}

auto unsoloed(const Cause &) -> Flag { return COMMANDS::unsoloed(); }

auto engaged(const Cause &found) -> Flag {
  return COMMANDS::quieted(found.at.node, false);
}

auto admitted(const Cause &found) -> Flag {
  return *COMMANDS::bypassed(found.at.node, found.at.lane, false) == '\0';
}

auto listened(const Cause &found) -> Flag {
  return COMMANDS::grouped(found.at.node, found.channel);
}

auto connected(const Cause &found) -> Flag {
  return *COMMANDS::joined(found.wire) == '\0';
}

auto raised(const Cause &found) -> Flag {
  CONTROL::SCRIPT::release({found.at.node, STAGE::VOLUME});
  return COMMANDS::dialled(found.at.node, STAGE::VOLUME, STAGE::UNITY);
}

using Mending = auto (*)(const Cause &found) -> Flag;

constexpr Mending MENDINGS[] = {::nothing,  ::unmuted,  ::unsoloed,  ::engaged,
                                ::admitted, ::listened, ::connected, ::raised};
static_assert(std::size(MENDINGS) == DIAGNOSIS::REPAIRS);

}  // namespace

auto SOUND::DIAGNOSIS::mend() -> Flag {
  const Cause cause = found();
  if (!::MENDINGS[cause.repair](cause)) return false;
  ask();
  return true;
}
