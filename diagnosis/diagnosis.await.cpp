// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../commands.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
namespace AWAIT = COMMANDS::AWAIT;

constexpr STRING::Hot NAME = "await.why";

Vector<TIMELINE::Placed> owed;
Flag waiting = false;

void stood(const Vector<TIMELINE::Placed> &) {
  ::waiting = false;
  DIAGNOSIS::ask();
}

auto dropped(Whole why) -> Flag {
  if (!std::exchange(::waiting, false)) return true;
  why == AWAIT::CHANGED ? DIAGNOSIS::ask() : DIAGNOSIS::close();
  return true;
}

}  // namespace

void SOUND::DIAGNOSIS::owe(const Voice &voice) {
  if (::owed.empty())
    ::owed.push_back({voice.track, voice.lane, voice.placement});
}

auto SOUND::DIAGNOSIS::awaited() -> Flag {
  const Vector<TIMELINE::Placed> clips = std::exchange(::owed, {});
  return !clips.empty() && wait(clips);
}

auto SOUND::DIAGNOSIS::wait(const Vector<TIMELINE::Placed> &clips) -> Flag {
  if (AWAIT::stand(clips, true)) return false;
  ::waiting = true;
  AWAIT::ask(
    {.name = ::NAME,
     .clips = clips,
     .run = ::stood,
     .dropped = ::dropped,
     .sounding = false,
     .complete = true});
  return true;
}

void SOUND::DIAGNOSIS::leave() {
  if (std::exchange(::waiting, false)) AWAIT::cancel();
}

auto SOUND::DIAGNOSIS::awaiting() -> Flag { return ::waiting; }
