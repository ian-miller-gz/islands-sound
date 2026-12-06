// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "session.store.span.hpp"

using namespace SOUND;

namespace {

constexpr STRING::Hot MUTED = "q";
constexpr STRING::Hot SOLO = "s";
constexpr STRING::Hot LANED = "l";

template <typename Seat>
auto worn(const Seat &seat, const String &lead) -> String {
  return (seat.muted ? std::format("{}{}\n", lead, ::MUTED) : String()) +
         (seat.solo ? std::format("{}{}\n", lead, ::SOLO) : String());
}

template <typename Seat>
auto wear(const String &tag, Seat &seat) -> Flag {
  if (tag == ::MUTED) return seat.muted = true;
  if (tag == ::SOLO) return seat.solo = true;
  return false;
}

}  // namespace

auto SOUND::SESSION::hushed(
  const ARRANGEMENT::Track &track, const String &lead) -> String {
  return ::worn(track, lead);
}

auto SOUND::SESSION::hushed(
  const ARRANGEMENT::TRACK::Lane &lane, const String &lead) -> String {
  return ::worn(lane, lead + ::LANED);
}

auto SOUND::SESSION::hush(const String &tag, ARRANGEMENT::Track &track)
  -> Flag {
  if (::wear(tag, track)) return true;
  return !track.lanes.empty() && hush(tag, track.lanes.back());
}

auto SOUND::SESSION::hush(const String &tag, ARRANGEMENT::TRACK::Lane &lane)
  -> Flag {
  return tag.starts_with(::LANED) && ::wear(tag.substr(1), lane);
}

auto SOUND::SESSION::hushes(const String &tag) -> Flag {
  ARRANGEMENT::Track probe = {.lanes = {{}}};
  return hush(tag, probe);
}
