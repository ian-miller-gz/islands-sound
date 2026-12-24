// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.export.hpp"
#include "views.files.hpp"
#include "views.plates.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot DOOR = "export";
constexpr STRING::Hot ASK = "export.ask";
constexpr STRING::Hot NOTE = "export.note";
constexpr STRING::Hot TAKE = "export.take";
constexpr STRING::Hot CANCEL = "export.cancel";
constexpr STRING::Hot CLOSE = "export.close";

Flag ran = false, ended = false;

void raised(GUI::Handle page, Flag on) {
  GUI::set(page, ::ASK, GUI::Visibility{on});
  GUI::set(page, ::NOTE, GUI::Text{String()});
  ::ended = false;
  if (!on) return;
  VIEWS::EXPORT::opened(page);
  VIEWS::EXPORT::FORM::opened();
}

auto batched(GUI::Handle page) -> Flag {
  const Flag runs = VIEWS::EXPORT::running(page, ::NOTE, ::CANCEL);
  ::ended = !runs && (::ended || ::ran);
  ::ran = runs;
  GUI::set(page, ::CANCEL, GUI::Text{TEXT::get(::ended ? ::CLOSE : ::CANCEL)});
  return runs;
}

}  // namespace

void SOUND::VIEWS::exporting() {
  const GUI::Handle page = document();
  const Flag standing = GUI::GET::visibility(page, ::ASK);
  if (GUI::GET::clicked(page, ::DOOR)) return ::raised(page, !standing);
  if (!standing) return;
  if (::batched(page)) {
    if (TOLD::awaited() && VIEWS::escaped()) COMMANDS::AWAIT::cancel();
    return;
  }
  const Flag formed = EXPORT::FORM::turned(page),
             moved = EXPORT::foldered(page);
  if (EXPORT::toggled(page) || formed || moved) {
    GUI::set(page, ::NOTE, GUI::Text{String()});
    ::ended = false;
  }
  EXPORT::listed(page);
  if (EXPORT::asked() || GUI::GET::clicked(page, ::TAKE))
    GUI::set(page, ::NOTE, GUI::Text{EXPORT::take(EXPORT::chosen())});
  if (ASK::busy() || FILES::stands() || MENU::standing()) return;
  if (GUI::GET::clicked(page, ::CANCEL) || VIEWS::escaped())
    ::raised(page, false);
}
