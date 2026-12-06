// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <sstream>

#include "../arrangement.hpp"

namespace SOUND::SESSION {

auto spanned(const ARRANGEMENT::TRACK::LANE::Clip &span) -> String;
auto spanned(std::istringstream &line) -> ARRANGEMENT::TRACK::LANE::Clip;

constexpr STRING::Hot HUNGTUNE = "pt";
constexpr STRING::Hot HUNGNAME = "pn";

inline auto hangs(const String &tag) -> Flag {
  return tag == HUNGTUNE || tag == HUNGNAME;
}

auto tuned(const ARRANGEMENT::TRACK::LANE::Clip &span) -> String;
void tune(
  const String &tag, std::istringstream &line,
  ARRANGEMENT::TRACK::LANE::Clip &span);
void tune(
  const String &tag, std::istringstream &line, ARRANGEMENT::TRACK::Lane &lane);
void hung(
  const String &tag, std::istringstream &line, ARRANGEMENT::TRACK::Lane &lane);

auto hushed(const ARRANGEMENT::Track &track, const String &lead) -> String;
auto hushed(const ARRANGEMENT::TRACK::Lane &lane, const String &lead) -> String;

auto hush(const String &tag, ARRANGEMENT::Track &track) -> Flag;
auto hush(const String &tag, ARRANGEMENT::TRACK::Lane &lane) -> Flag;

auto hushes(const String &tag) -> Flag;

constexpr STRING::Hot CHANNELLED = "h";

auto channelled(const ARRANGEMENT::TRACK::Lane &lane, const String &lead)
  -> String;

void channel(std::istringstream &line, ARRANGEMENT::TRACK::Lane &lane);

constexpr STRING::Hot FORCED = "v";

auto forced(const ARRANGEMENT::TRACK::Lane &lane, const String &lead) -> String;

void force(std::istringstream &line, ARRANGEMENT::TRACK::Lane &lane);

}  // namespace SOUND::SESSION
