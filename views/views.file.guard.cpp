// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/graphics/windows.hpp>

#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.file.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;
namespace FILE = VIEWS::FILE;

constexpr STRING::Hot GUARD = "file.guard";
constexpr STRING::Hot HEAD = "ask.guard.head", UNNAMED = "ask.guard.unnamed";
constexpr STRING::Hot SAVES = "ask.guard.save", DISCARDS = "ask.guard.discard",
                      CANCELS = "ask.guard.cancel";
constexpr STRING::Hot FRESH = "told.fresh";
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
    return VIEWS::TOLD::say(COMMANDS::open(act.name));
  if (act.intent != FILE::FRESH) return;
  COMMANDS::fresh();
  VIEWS::TOLD::say(TEXT::get(::FRESH));
}

void save() {
  const String name = SESSION::held().name;
  if (name.empty() || SESSION::stale(name)) {
    ::saving = true;
    return FILE::sheet(true);
  }
  const String said = COMMANDS::save(name);
  VIEWS::TOLD::say(said);
  if (FILE::refused(said))
    ::want = {};
  else
    ::go();
}

void left(SHELL::Session &session) {
  FILE::ask(FILE::QUIT);
  session.print(COMMANDS::dirty() ? "leave asked" : "leaving");
}

[[maybe_unused]] const Flag offered = COMMANDS::offer({{"leave", "", ::left}});

}  // namespace

auto SOUND::VIEWS::FILE::refused(const String &said) -> Flag {
  return said.find("refused") != String::npos;
}

void SOUND::VIEWS::FILE::ask(Intent intent, const String &name) {
  ::want = {intent, name};
  ::saving = false;
  if (!COMMANDS::dirty()) return ::go();
  const String &held = SESSION::held().name;
  ASK::raise(
    ::GUARD,
    {TEXT::get(::HEAD),
     held.empty() ? TEXT::get(::UNNAMED) : held,
     {TEXT::get(::SAVES), TEXT::get(::DISCARDS), TEXT::get(::CANCELS)}});
}

void SOUND::VIEWS::FILE::guard(Flag saved) {
  GFX::WINDOWS::MAIN::hold(true);
  if (GFX::WINDOWS::MAIN::closing()) ask(QUIT);
  const Whole door = ASK::taken(::GUARD);
  if (door == ::SAVE) return ::save();
  if (door == ::DISCARD) return ::go();
  if (door == ::CANCEL) ::want = {};
  if (!::saving) return;
  if (saved) return ::go();
  if (!sheeted()) ::want = {}, ::saving = false;
}
