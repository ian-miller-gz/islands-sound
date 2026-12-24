// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.refusals.hpp"

#include "../kind.hpp"
#include "../text.hpp"

namespace {
using namespace SOUND;

struct Reason {
  STRING::Hot why, key;
};

constexpr Reason REASONS[] = {
  {"no such node", "refused.device"},
  {"port wires itself", "refused.itself"},
  {"no such out", "refused.port"},
  {"no such in", "refused.port"},
  {"kinds differ", "refused.kinds"},
  {"types differ", "refused.types"},
  {"already wired", "refused.wired"},
  {"surface crosses tracks", "refused.tracks"},
  {"out crosses pages", "refused.tracks"},
  {"tracks circle", "refused.circle"},
  {"no such lane", "refused.lane"},
  {"lane sending, recording", "refused.fed"},
  {"unreadable", "refused.unreadable"},
  {"not audio", "refused.foreign"},
  {"audio damaged", "refused.damaged"},
  {"audio file too large", "refused.large"},
  {"sound too long", "refused.long"},
  {"not one Vorbis stream", "refused.vorbis"},
  {"sample format unsupported", "refused.format"},
  {"too many lanes", "refused.channels"},
  {"no frames", "refused.empty"},
  {"no track", "refused.trackless"},
  {"no span", "refused.crowded"},
  {"no such plug", "refused.device"},
  {"no such preset", "refused.preset"},
  {"not MIDI", "refused.midi.foreign"},
  {"file cut short", "refused.midi.cut"},
  {"damaged event", "refused.midi.damaged"},
  {"no time division", "refused.midi.clockless"},
  {"format 2 patterns", "refused.midi.separate"},
  {"unknown format", "refused.midi.unknown"},
  {"file too large", "refused.midi.large"},
  {"song too long", "refused.midi.long"},
  {"no notes", "refused.midi.empty"},
  {"file not written", "refused.midi.unwritten"}};

struct Lane {
  STRING::Hot doing, key;
};

constexpr Lane LANES[] = {
  {" sending", "refused.sending"}, {" recording", "refused.recording"}};
constexpr STRING::Hot LANED = "lane ";

auto laned(const String &why) -> String {
  if (!why.starts_with(::LANED)) return {};
  for (const Lane &lane : ::LANES) {
    if (!why.ends_with(lane.doing)) continue;
    const Whole from = String(::LANED).size();
    const Whole wide = why.size() - String(lane.doing).size() - from;
    const Whole kind = KIND::meant(why.substr(from, wide).c_str());
    return TEXT::fill(lane.key, TEXT::get(KIND::shown(kind)));
  }
  return {};
}

}  // namespace

auto SOUND::VIEWS::REFUSALS::said(const String &why) -> String {
  for (const ::Reason &reason : ::REASONS)
    if (why == reason.why) return TEXT::get(reason.key);
  const String lane = ::laned(why);
  return lane.empty() ? why : lane;
}
