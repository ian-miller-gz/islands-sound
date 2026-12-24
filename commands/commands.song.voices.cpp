// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../kind.hpp"
#include "../text.hpp"
#include "commands.song.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

constexpr STRING::Hot PROGRAM = "song.program", DRUMS = "song.drums";

auto drummed(const MIDIFILE::Part &part) -> Flag {
  return part.channel % KIND::CHANNELS == MIDIFILE::DRUMS;
}

auto programmed(const MIDIFILE::Part &part) -> Whole {
  return part.choices.empty() ? 0 : part.choices.front().program;
}

struct Voice {
  Whole until = 0;
  STRING::Hot plug = "";
};

constexpr Voice VOICES[] = {
  {16, "tine"},     {24, "drawbar"},   {38, "pluck"},   {40, "mono"},
  {45, "ensemble"}, {47, "pluck"},     {48, "polymod"}, {56, "ensemble"},
  {80, "polymod"},  {104, "supersaw"}, {108, "pluck"},  {109, "tine"},
  {112, "polymod"}, {120, "tine"},     {128, "polymod"}};
constexpr STRING::Hot ORGAN = "drawbar", BENT = "polymod";

}  // namespace

auto SOUND::COMMANDS::SONG::called(const MIDIFILE::Part &part) -> String {
  if (!part.name.empty()) return part.name;
  if (::drummed(part)) return TEXT::get(::DRUMS);
  return TEXT::get(std::format("{}.{}", ::PROGRAM, ::programmed(part)));
}

auto SOUND::COMMANDS::SONG::voiced(const MIDIFILE::Part &part) -> STRING::Hot {
  if (::drummed(part)) return KIT;
  const Whole program = ::programmed(part);
  const ::Voice *voice = std::ranges::find_if(
    ::VOICES, [&](const ::Voice &row) { return program < row.until; });
  if (voice == std::end(::VOICES)) return ::BENT;
  const Flag organ = String(voice->plug) == ::ORGAN;
  return organ && !part.bends.empty() ? ::BENT : voice->plug;
}
