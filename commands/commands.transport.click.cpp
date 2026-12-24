// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../commands.hpp"
#include "../render.hpp"
#include "../transport.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot RUNNING = "on";
constexpr STRING::Hot RESTING = "off";

}  // namespace

void SOUND::COMMANDS::click(SHELL::Session &session) {
  if (session.arguments.size() > 1)
    TRANSPORT::CLICK::sound(session.arguments[1] == ::RUNNING);
  const RENDER::CLICK::Struck struck = RENDER::CLICK::struck();
  session.print(std::format(
    "metronome {} strokes {} accents {}",
    TRANSPORT::CLICK::sounding() ? ::RUNNING : ::RESTING, struck.strokes,
    struck.accents));
}

void SOUND::COMMANDS::count(SHELL::Session &session) {
  if (!numbered(session, 1)) return;
  if (session.arguments.size() > 1)
    TRANSPORT::CLICK::count(counted(session.arguments[1]));
  session.print(std::format(
    "countin {} {}", TRANSPORT::CLICK::counted(),
    TRANSPORT::marker().counting ? "counting" : "idle"));
}
