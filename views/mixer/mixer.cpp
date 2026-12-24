// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../stage.hpp"
#include "../../timeline.hpp"
#include "mixer.internal.hpp"

namespace {
using namespace SOUND;
namespace MIXER = SOUND::VIEWS::MIXER;
namespace LEVELS = SOUND::VIEWS::LEVELS;

constexpr Whole LAST = 1;

void run() {
  const GUI::Handle page = VIEWS::document();
  const MIXER::Desk &desk = MIXER::desk();
  MIXER::wheel(page, desk);
  MIXER::follow(page, desk);
  MIXER::frame(page, desk);
  LEVELS::menu(page);
}

auto heard(const String &root) -> String {
  const LEVELS::Meter &meter = LEVELS::meter(root);
  const Flag over = meter.left.clipped || meter.right.clipped;
  return std::format(
    "level {:.1f} {:.1f} hold {:.1f} {:.1f}{}", meter.left.level,
    meter.right.level, meter.left.hold, meter.right.hold,
    over ? " clipped" : "");
}

auto stated(const MIXER::Strip &strip) -> String {
  String said = std::format("strip {} {}", strip.track, strip.name);
  for (const Whole parameter : {STAGE::VOLUME, STAGE::PAN})
    said +=
      " " + STAGE::spoken(
              parameter, LEVELS::value(LEVELS::address(strip.root, parameter)));
  if (TIMELINE::muted(strip.track, NONE)) said += " muted";
  if (TIMELINE::soloed(strip.track, NONE)) said += " solo";
  for (const MIXER::Send &send : strip.sends) said += " [" + send.text + "]";
  return said;
}

void state(SHELL::Session &session) {
  const MIXER::Desk &desk = MIXER::desk();
  session.print(std::format("mixer strips {}", desk.strips.size()));
  for (const MIXER::Strip &strip : desk.strips) {
    session.print(::stated(strip));
    session.print(std::format("meter {} {}", strip.track, ::heard(strip.root)));
  }
}

[[maybe_unused]] const Flag offered = VIEWS::offer(
  {.name = MIXER::NAME,
   .place = ::LAST,
   .flat = true,
   .controls = {VIEWS::PAN},
   .run = ::run,
   .state = ::state});

}  // namespace
