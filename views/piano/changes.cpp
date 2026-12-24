// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../transport.hpp"
#include "../views.changes.hpp"
#include "../views.choose.hpp"
#include "piano.doors.hpp"
#include "piano.internal.hpp"
#include "piano.keys.hpp"

namespace {
using namespace SOUND;
namespace CHANGES = SOUND::VIEWS::CHANGES;
namespace CHOOSE = SOUND::VIEWS::CHOOSE;

struct Door {
  STRING::Hot id = "", stem = "";
  CHOOSE::Kind kind = CHOOSE::KEY;
  auto (*stands)(Whole at) -> Flag = nullptr;
};

template <auto kept>
auto stands(Whole at) -> Flag {
  return CHANGES::stands(TRANSPORT::held().*kept, at);
}

constexpr Door DOORS[] = {
  {"piano.change.key", "key", CHOOSE::KEY, ::stands<&Setting::keys>},
  {"piano.change.tempo", "tempo", CHOOSE::TEMPO, ::stands<&Setting::tempos>},
  {"piano.change.metre", "metre", CHOOSE::METRE, ::stands<&Setting::metres>}};

}  // namespace

void SOUND::VIEWS::ROLL::changes() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  for (const ::Door &door : ::DOORS) {
    if (!GUI::GET::clicked(page, door.id)) continue;
    const Whole at = TRANSPORT::barred(marked()).from;
    if (door.stands(at)) return void(CHANGES::refused(door.stem));
    CHOOSE::raise(door.kind, at, {{}, door.id});
  }
}
