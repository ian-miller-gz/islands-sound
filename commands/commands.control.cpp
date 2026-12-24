// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <format>

#include "../commands.hpp"
#include "../control.hpp"
#include "../timeline.hpp"
#include "commands.control.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ON = "on";
constexpr STRING::Hot OFF = "off";
constexpr Whole ONCE = 1;

}  // namespace

auto SOUND::COMMANDS::reeled() -> String {
  const CONTROL::Reel reel = CONTROL::reel();
  const Whole track = CONTROL::driven();
  const String tapped =
    reel.tapped == 0 ? String() : std::format(" tapped {}", reel.tapped);
  const String dialled =
    reel.dialled == 0 ? String() : std::format(" dialled {}", reel.dialled);
  return std::format(
    "control track {} record {} take {} at {} frames {} notes {} heard {} "
    "turned {}{}{}",
    track == NONE ? String("none") : std::to_string(track),
    reel.armed ? "armed" : "off", reel.taking ? "running" : "idle", reel.at,
    reel.frames, reel.notes, reel.heard, reel.turned, tapped, dialled);
}

void SOUND::COMMANDS::beat(SHELL::Session &session) {
  if (!numbered(session, 1)) return;
  const Whole times =
    session.arguments.size() > 1 ? counted(session.arguments[1]) : ::ONCE;
  for (Whole tended = 0; tended < times; ++tended) tend();
  session.print(std::format("beat {}", times));
}

void SOUND::COMMANDS::drive(SHELL::Session &session) {
  if (!numbered(session, 1, 2)) return;
  if (session.arguments.size() > 1) {
    const Whole track = counted(session.arguments[1]);
    if (track >= TIMELINE::held().tracks.size())
      return session.print("drive refused: no such track");
    const Whole lanes = TIMELINE::held().tracks[track].lanes.size();
    const Whole lane =
      session.arguments.size() > 2 ? counted(session.arguments[2]) : NONE;
    if (lane != NONE && lane >= lanes)
      return session.print("drive refused: no such lane");
    CONTROL::drive(track, lane);
  }
  tend();
  session.print(reeled());
}

void SOUND::COMMANDS::hear(SHELL::Session &session) {
  if (session.arguments.size() < 2)
    return session.print("hear <frames> [level]");
  if (!numbered(session, 1)) return;
  tend();
  const Whole frames = counted(session.arguments[1]);
  const Float level = session.arguments.size() > 2
                        ? std::strtof(session.arguments[2].c_str(), nullptr)
                        : 1.0f;
  const AUDIO::Sample held =
    static_cast<AUDIO::Sample>(std::clamp(level, -1.0f, 1.0f) * (SCALE - 1.0f));
  const Vector<AUDIO::Sample> block(frames * CHANNELS, held);
  CONTROL::hear(block.data(), frames);
  session.print(reeled());
}

void SOUND::COMMANDS::record(SHELL::Session &session) {
  if (session.arguments.size() > 1) {
    const String &want = session.arguments[1];
    if (want != ON && want != OFF) return session.print("record [on|off]");
    CONTROL::arm(want == ON);
  }
  tend();
  session.print(reeled());
}
