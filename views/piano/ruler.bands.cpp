// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>

#include "../views.flags.hpp"
#include "piano.grid.hpp"
#include "piano.ruler.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace RULER = SOUND::VIEWS::ROLL::RULER;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr STRING::Hot RULERS = "rulers";
constexpr STRING::Hot PANEL = "panel";
constexpr STRING::Hot DRESS = "clear";
constexpr Float ORIGIN = 0.0f, UNDER = 40.0f;

VIEWS::Sided<VIEWS::Pool> pool;

auto slot(Whole at) -> String {
  return std::format("{}.{}", RULER::overlay(), at);
}

auto pan() -> GUI::NGA::Pan {
  return GUI::NGA::GET::pan(VIEWS::document(), ROLL::board().c_str());
}

auto strip(Float west) -> RULER::Band {
  const Float grain = ROLL::grain();
  return {ROLL::strip(), 0, west * grain, ROLL::window().w * grain, ::ORIGIN};
}

void build(Whole count) {
  const GUI::Handle page = VIEWS::document();
  const String parent = RULER::overlay();
  for (Whole at = ::pool().stood; at < count; ++at) {
    GUI::NODES::create(page, parent.c_str(), ::PANEL, ::slot(at).c_str());
    GUI::set(page, ::slot(at).c_str(), GUI::Style{::DRESS});
  }
  VIEWS::built(::pool(), count);
}

}  // namespace

void SOUND::VIEWS::ROLL::RULER::lay(const Vector<Band> &bands) {
  const GUI::Handle page = VIEWS::document();
  VIEWS::reborn(::pool());
  if (!SYSTEMS::GET::wrapped()) return;
  if (bands.size() > ::pool().stood) ::build(bands.size());
  VIEWS::light(::pool(), ::slot, bands.size());
  const Float wide = GUI::GET::measured(page, RULER::overlay().c_str()).w;
  const Float deep = GUI::GET::measured(page, ROLL::strip().c_str()).h;
  for (const Band &band : bands) {
    GUI::set(page, band.id.c_str(), GUI::Position{::ORIGIN, band.top});
    GUI::set(page, band.id.c_str(), GUI::Extent{wide, deep});
  }
}

auto SOUND::VIEWS::ROLL::RULER::overlay() -> String {
  return std::format("{}.{}", face().name, ::RULERS);
}

auto SOUND::VIEWS::ROLL::RULER::top(Whole system) -> Float {
  const GUI::Handle page = VIEWS::document();
  const Float north = GUI::GET::position(page, board().c_str()).y;
  const Float down = ::pan().y;
  return north + (SYSTEMS::GET::systems()[system].north - down) * scaled();
}

auto SOUND::VIEWS::ROLL::RULER::bands() -> Vector<Band> {
  if (!SYSTEMS::GET::wrapped()) return {::strip(::pan().x)};
  const Vector<SYSTEMS::System> &table = SYSTEMS::GET::systems();
  const Whole first = SYSTEMS::GET::held(::pan().y);
  const Whole last = SYSTEMS::GET::held(::pan().y + window().h);
  Vector<Band> bands;
  for (Whole system = first; system <= last; ++system) {
    const SYSTEMS::System &one = table[system];
    bands.push_back(
      {::slot(system - first), system, Float(one.first),
       Float(one.last - one.first), top(system)});
  }
  return bands;
}

void SOUND::VIEWS::ROLL::RULER::shown(Flag wrapped) {
  const GUI::Handle page = VIEWS::document();
  GUI::set(page, overlay().c_str(), GUI::Visibility{wrapped});
  GUI::set(page, strip().c_str(), GUI::Visibility{!wrapped});
  const Float top = wrapped ? ::ORIGIN : ::UNDER;
  GUI::set(page, board().c_str(), GUI::Position{::ORIGIN, top});
  if (wrapped) VIEWS::furled(strip());
}
