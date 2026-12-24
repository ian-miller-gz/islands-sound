// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../views.automate.hpp"
#include "levels.menu.hpp"

namespace {
using namespace SOUND;
namespace LEVELS = SOUND::VIEWS::LEVELS;
namespace AUTOMATE = SOUND::VIEWS::AUTOMATE;
using LEVELS::Act;
using LEVELS::Offered;

void reset(const Offered &on) {
  LEVELS::put(on.address, LEVELS::described(on.address).resting);
}

void type(const Offered &on) {
  const GUI::Handle page = VIEWS::document();
  if (GUI::edit(page, on.typed.c_str()) != 0) return;
  const Whole end = GUI::GET::text(page, on.typed.c_str()).size();
  GUI::set(page, on.typed.c_str(), GUI::Caret{.at = end, .from = 0});
}

auto engaged(const Offered &on) -> Flag {
  return CONTROL::same(CONTROL::MAP::listening(), on.address) ||
         CONTROL::MAP::bound(on.address).number != NONE;
}

auto idle(const Offered &on) -> Flag { return !::engaged(on); }
void arm(const Offered &on) { CONTROL::MAP::arm(on.address); }
void disarm(const Offered &on) { CONTROL::MAP::disarm(on.address); }
void automate(const Offered &on) { AUTOMATE::open(on.address); }
auto unmade(const Offered &on) -> Flag { return AUTOMATE::offered(on.address); }
auto made(const Offered &on) -> Flag { return AUTOMATE::standing(on.address); }
void restore(const Offered &on) { CONTROL::restore(on.address); }
void release(const Offered &on) { COMMANDS::released(on.address); }

auto overridden(const Offered &on) -> Flag {
  return CONTROL::overridden(on.address);
}

auto scripted(const Offered &on) -> Flag {
  return CONTROL::SCRIPT::holding(on.address);
}

const Vector<Act> ACTS = {
  {"menu.params.reset", ::reset},
  {"menu.params.type", ::type},
  {"menu.params.arm", ::arm, ::idle},
  {"menu.params.disarm", ::disarm, ::engaged},
  {"menu.params.restore", ::restore, ::overridden},
  {"menu.params.release", ::release, ::scripted},
  {AUTOMATE::MAKES, ::automate, ::unmade},
  {AUTOMATE::SHOWS, ::automate, ::made}};

}  // namespace

auto SOUND::VIEWS::LEVELS::acts() -> const Vector<Act> & { return ::ACTS; }
