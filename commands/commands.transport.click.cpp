// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../render.hpp"
#include "../transport.hpp"
#include "commands.internal.hpp"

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
  if (session.arguments.size() > 1)
    TRANSPORT::CLICK::count(
      std::strtoul(session.arguments[1].c_str(), nullptr, 10));
  session.print(std::format(
    "countin {} {}", TRANSPORT::CLICK::counted(),
    TRANSPORT::marker().counting ? "counting" : "idle"));
}
