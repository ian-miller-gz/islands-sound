// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.titled.hpp"

#include <format>

#include "../kind.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "commands.automate.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot DIGITS = "0123456789";
constexpr STRING::Hot NUMBERED = "{} {}";

auto counted(const String &name) -> Whole {
  const Whole last = name.find_last_not_of(::DIGITS);
  return last == String::npos ? 0 : last + 1;
}

}  // namespace

auto SOUND::COMMANDS::given(const String &name) -> Flag {
  return name.empty() || KIND::meant(name.substr(0, ::counted(name))) != NONE;
}

auto SOUND::COMMANDS::called(const String &name, Whole kind) -> String {
  if (!given(name)) return name;
  const String plain = TEXT::get(KIND::shown(kind));
  const String count = name.substr(::counted(name));
  return count.empty() ? plain : std::format(::NUMBERED, plain, count);
}

auto SOUND::COMMANDS::called(
  const String &name, Whole kind, const String &drives) -> String {
  return given(name) && !drives.empty() ? drives : called(name, kind);
}

auto SOUND::COMMANDS::titled(Whole track, Whole lane) -> String {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size()) return {};
  const ARRANGEMENT::TRACK::Lane &held = tracks[track].lanes[lane];
  const Address drives = AUTOMATE::driven(track, lane);
  return called(
    held.name, held.kind,
    drives.node.empty() ? String() : AUTOMATE::named(drives));
}
