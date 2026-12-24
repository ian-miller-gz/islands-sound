// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../inventory.hpp"
#include "../../text.hpp"
#include "../views.ask.hpp"
#include "../views.files.hpp"
#include "../views.refusals.hpp"
#include "acts.internal.hpp"
#include "boxes.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot FIND = "menu.box.find";
constexpr STRING::Hot MISSING = "clip.missing";
constexpr STRING::Hot FOUND = "told.audio.found";
constexpr STRING::Hot DAMAGED = "told.audio.damaged";

Whole sought = NONE;

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::marked(Whole stock, const String &name)
  -> String {
  return INVENTORY::missing(stock) ? TEXT::fill(::MISSING, name) : name;
}

void SOUND::VIEWS::ARRANGEMENT::find(Whole stock) {
  ::sought = stock;
  FILES::raise(::FIND, TEXT::get(::FIND));
}

void SOUND::VIEWS::ARRANGEMENT::found() {
  const String path = FILES::taken(::FIND);
  if (path.empty() || !INVENTORY::missing(::sought)) return;
  const STRING::Hot why = INVENTORY::found(::sought, path);
  if (why[0] != '\0') return FILES::refused(REFUSALS::said(why));
  const Stock &stock = INVENTORY::held().stocks[::sought];
  TOLD::say(TEXT::fill(stock.take.cut ? ::DAMAGED : ::FOUND, stock.name));
  FILES::lower();
}
