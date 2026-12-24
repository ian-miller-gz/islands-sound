// SPDX-License-Identifier: AGPL-3.0-or-later

#include <island/gui/nga.hpp>

#include "../../text.hpp"
#include "levels.menu.hpp"

namespace {
using namespace SOUND;
using VIEWS::LEVELS::Act;
using VIEWS::LEVELS::Offered;

constexpr STRING::Hot CLAIM = "levels";

VIEWS::Sided<Vector<Offered>> offers;

struct Raised {
  Offered on;
  Vector<Whole> run;
};
VIEWS::Sided<Raised> raised;

void took() {
  const Whole row = VIEWS::MENU::taken(::CLAIM);
  const Raised held = ::raised();
  if (row >= held.run.size()) return;
  VIEWS::LEVELS::acts()[held.run[row]].act(held.on);
}

auto over(GUI::Handle page, const Offered &on, const GUI::NGA::Ask &ask)
  -> Flag {
  if (!GUI::GET::visibility(page, on.id.c_str())) return false;
  const GUI::Position at = GUI::GET::origin(page, on.id.c_str());
  const GUI::Extent size = GUI::GET::measured(page, on.id.c_str());
  return ask.x >= at.x && ask.x < at.x + size.w && ask.y >= at.y &&
         ask.y < at.y + size.h;
}

auto found(GUI::Handle page) -> const Offered * {
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
  const Offered *held = nullptr;
  if (ask.board.empty()) return held;
  for (const Offered &on : ::offers())
    if (::over(page, on, ask)) held = &on;
  return held;
}

void raise(const Offered &on, const GUI::NGA::Ask &ask) {
  Vector<String> labels, lines;
  ::raised() = {.on = on};
  const Vector<Act> &acts = VIEWS::LEVELS::acts();
  for (Whole at = 0; at < acts.size(); ++at) {
    if (acts[at].shown != nullptr && !acts[at].shown(on)) continue;
    ::raised().run.push_back(at);
    labels.push_back(TEXT::get(acts[at].key));
    lines.push_back(VIEWS::TOOLTIPS::filled(acts[at].key));
  }
  VIEWS::MENU::raise(labels, ask.x, ask.y, ::CLAIM);
  VIEWS::MENU::tips(lines);
}

}  // namespace

void SOUND::VIEWS::LEVELS::offer(
  const String &id, const Address &address, const String &typed) {
  ::offers().push_back({.id = id, .address = address, .typed = typed});
}

auto SOUND::VIEWS::LEVELS::offered(GUI::Handle page) -> Flag {
  return ::found(page) != nullptr;
}

void SOUND::VIEWS::LEVELS::menu(GUI::Handle page) {
  ::took();
  if (const Offered *on = ::found(page); on != nullptr)
    ::raise(*on, GUI::NGA::GET::asked(page));
  ::offers().clear();
}
