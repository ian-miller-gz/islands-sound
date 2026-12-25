// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../text.hpp"
#include "commands.await.seen.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS::AWAIT;

constexpr STRING::Hot MISSING = "told.audio.missing";
constexpr STRING::Hot NOTES[] = {
  "told.await.left", "told.await.changed", "told.await.bare"};

struct Held {
  Act act;
  Seen seen;
};

Held waiting;
String line;

auto standing() -> Flag { return *held() != '\0'; }

auto taken() -> Act {
  TIMELINE::DERIVE::first({});
  return std::exchange(::waiting, Held{}).act;
}

void off(Whole why) {
  const Act act = ::taken();
  if (act.dropped != nullptr && act.dropped(why)) return;
  ::line = TEXT::fill(::NOTES[why], TEXT::get(act.name));
}

void settle() {
  if (!stand(::waiting.act.clips, ::waiting.act.complete)) return;
  if (::waiting.act.sounding && bare(::waiting.act.clips)) return ::off(BARE);
  const Act act = ::taken();
  act.run(act.clips);
}

void hold(const Act &act) {
  ::waiting = {act, seen(act.clips)};
  Vector<ARRANGEMENT::TRACK::LANE::Clip> clips;
  for (const Seen::Row &row : ::waiting.seen.rows) clips.push_back(row.clip);
  TIMELINE::DERIVE::first(clips);
}

}  // namespace

void SOUND::COMMANDS::AWAIT::ask(const Act &act) {
  const Flag again = ::standing() && ::waiting.act.run == act.run &&
                     ::waiting.act.clips == act.clips;
  cancel();
  if (again) return;
  if (const String file = act.sounding ? lost(act.clips) : String();
      !file.empty())
    return void(::line = TEXT::fill(::MISSING, file));
  ::hold(act);
  ::settle();
  if (::standing()) ::line.clear();
}

void SOUND::COMMANDS::AWAIT::tend() {
  if (!::standing()) return;
  unmoved(::waiting.seen) ? ::settle() : ::off(CHANGED);
}

void SOUND::COMMANDS::AWAIT::cancel() {
  if (::standing()) ::off(LEFT);
}

auto SOUND::COMMANDS::AWAIT::held() -> STRING::Hot {
  return ::waiting.act.name;
}

auto SOUND::COMMANDS::AWAIT::told() -> String {
  return std::exchange(::line, String());
}
