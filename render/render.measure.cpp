// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <island/audio.hpp>

#include "render.live.hpp"
#include "render.voice.internal.hpp"
#include "render.words.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ABSENT = "none";
constexpr STRING::Hot RESET = "reset";
constexpr Whole ASKED = 2;

auto percent(Whole parts) -> Float {
  return Float(parts) * RENDER::LOAD::PERCENT / RENDER::LOAD::PARTS;
}

void device(SHELL::Session &session) {
  const AUDIO::Report report = AUDIO::GET::report();
  if (report.driver.empty())
    return session.print(std::format("device {}", ::ABSENT));
  const String asked = report.asked == AUDIO::UNSTATED
                         ? String(::ABSENT)
                         : std::to_string(report.asked);
  session.print(
    std::format(
      "device {} rate {} asked {} granted {}", report.driver, report.rate,
      asked, report.granted));
}

void load(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == ::ASKED && said[1] == ::RESET) {
    RENDER::LOAD::reset();
    return session.print(std::format("load {}", ::RESET));
  }
  const RENDER::LOAD::Reading reading = RENDER::LOAD::reading();
  session.print(
    std::format(
      "load calls {} late {} worst {:.1f}% mean {:.1f}%", reading.calls,
      reading.late, ::percent(reading.worst), ::percent(reading.mean)));
}

void loopback(SHELL::Session &session) {
  const Vector<Whole> stamps = RENDER::ONSET::taken(RENDER::ONSET::sounded);
  const Vector<Whole> placed = RENDER::ONSET::taken(RENDER::ONSET::placed);
  if (stamps.empty()) session.print("loopback 0");
  for (Whole at = 0; at < stamps.size(); ++at)
    session.print(std::format("loopback {} {}", at + 1, stamps[at]));
  for (Whole at = 0; at < placed.size(); ++at)
    session.print(std::format("placed {} {}", at + 1, placed[at]));
}

void live(SHELL::Session &session) {
  const RENDER::LIVE::Reading reading = RENDER::LIVE::read();
  session.print(
    std::format("live direct {} handed {}", reading.direct, reading.handed));
}

}  // namespace

auto SOUND::RENDER::measures() -> Vector<SHELL::Command> {
  return {
    {"device", "", ::device},
    {"load", "", ::load},
    {"loopback", "", ::loopback},
    {"live", "", ::live}};
}
