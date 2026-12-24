// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/graphics/windows.hpp>

#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.file.hpp"

namespace {
using namespace SOUND;
namespace FILE = VIEWS::FILE;

constexpr STRING::Hot GUARD = "file.guard";
constexpr STRING::Hot HEAD = "ask.guard.head", UNNAMED = "ask.guard.unnamed";
constexpr STRING::Hot SAVES = "ask.guard.save", DISCARDS = "ask.guard.discard",
                      CANCELS = "ask.guard.cancel";
constexpr STRING::Hot FRESH = "told.fresh";
constexpr STRING::Hot RUNNING = "told.take.running";
enum Door : Whole { SAVE, DISCARD, CANCEL };

struct Want {
  Whole intent = FILE::NOTHING;
  String name;
};
Want want;
Flag saving = false;

void go() {
  const ::Want act = std::exchange(::want, {});
  ::saving = false;
  if (act.intent == FILE::QUIT) return GFX::WINDOWS::MAIN::shut();
  if (act.intent == FILE::OPEN)
    return VIEWS::TOLD::say(COMMANDS::open(act.name).notice);
  if (act.intent == FILE::FOUND)
    return VIEWS::TOLD::say(COMMANDS::SONG::founded(act.name).notice);
  if (act.intent != FILE::FRESH) return;
  COMMANDS::fresh();
  VIEWS::TOLD::say(TEXT::get(::FRESH));
}

auto safe() -> Flag { return !COMMANDS::dirty() && !COMMANDS::unbacked(); }

void saved() {
  if (!COMMANDS::unbacked()) return ::go();
  ::want = {}, ::saving = false;
  VIEWS::TOLD::say(TEXT::get(::RUNNING));
}

void save() {
  const String name = SESSION::held().name;
  if (name.empty() || SESSION::stale(name)) {
    ::saving = true;
    return FILE::sheet(true);
  }
  const COMMANDS::Answer told = COMMANDS::save(name);
  VIEWS::TOLD::say(told.notice);
  if (told.done)
    ::saved();
  else
    ::want = {};
}

void left(SHELL::Session &session) {
  FILE::ask(FILE::QUIT);
  session.print(::safe() ? "leaving" : "leave asked");
}

[[maybe_unused]] const Flag offered = COMMANDS::offer({{"leave", "", ::left}});

}  // namespace

void SOUND::VIEWS::FILE::ask(Intent intent, const String &name) {
  ::want = {intent, name};
  ::saving = false;
  if (::safe()) return ::go();
  const String &held = SESSION::held().name;
  ASK::raise(
    ::GUARD, {TEXT::get(::HEAD),
              held.empty() ? TEXT::get(::UNNAMED) : held,
              {::SAVES, ::DISCARDS, ::CANCELS}});
}

auto SOUND::VIEWS::FILE::asking() -> Flag { return ::want.intent != NOTHING; }

void SOUND::VIEWS::FILE::guard(Flag saved) {
  GFX::WINDOWS::MAIN::hold(true);
  if (GFX::WINDOWS::MAIN::closing()) ask(QUIT);
  const Whole door = ASK::taken(::GUARD);
  if (door == ::SAVE) return ::save();
  if (door == ::DISCARD) return COMMANDS::discard(), ::go();
  if (door == ::CANCEL) ::want = {};
  if (!::saving) return;
  if (saved) return ::saved();
  if (!sheeted()) ::want = {}, ::saving = false;
}
