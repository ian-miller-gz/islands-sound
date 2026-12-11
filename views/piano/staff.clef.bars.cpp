// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../boards.hpp"
#include "piano.paper.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SIGNS = SOUND::VIEWS::ROLL::STAFF::SIGNS;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr STRING::Hot BAR = "bar";
constexpr STRING::Hot INK = "staffstem", RULED = "rulerink";
constexpr STRING::Hot LABEL = "label";
constexpr Float LETTER = 13.0f;
constexpr Whole CLEFS = 2, LATER = 1;

VIEWS::Sided<Whole> stood;
VIEWS::Sided<Whole> born;

auto bar(Whole system) -> String {
  return std::format("{}.{}.{}", ROLL::board(), ::BAR, system);
}

void build(GUI::Handle page, Whole count) {
  if (VIEWS::reborn(::born())) ::stood() = 0;
  for (Whole system = std::max(count, ::LATER); system < ::stood(); ++system) {
    for (Whole at = 0; at < ::CLEFS; ++at)
      BOARDS::drop(page, SIGNS::clef(at, system));
    BOARDS::drop(page, ::bar(system));
  }
  for (Whole system = std::max(::stood(), ::LATER); system < count; ++system) {
    for (Whole at = 0; at < ::CLEFS; ++at)
      SIGNS::inked(
        page, SIGNS::clef(at, system), ::LABEL, ROLL::PAPER::INK, ::INK);
    SIGNS::inked(page, ::bar(system), ::LABEL, ROLL::PAPER::INK, ::RULED);
  }
  ::stood() = count;
}

void copied(GUI::Handle page, const String &from, const String &to, Float top) {
  const GUI::Position at = GUI::GET::position(page, from.c_str());
  GUI::set(page, to.c_str(), GUI::Text{GUI::GET::text(page, from.c_str())});
  GUI::set(page, to.c_str(), GUI::Size{GUI::GET::size(page, from.c_str())});
  GUI::set(page, to.c_str(), GUI::Position{at.x, at.y + top});
  GUI::set(page, to.c_str(), GUI::GET::extent(page, from.c_str()));
}

void numbered(GUI::Handle page, Whole system, Whole first, Float zoom) {
  const String id = ::bar(system), clef = SIGNS::clef(0, system);
  const GUI::Position at = GUI::GET::position(page, clef.c_str());
  const Float tall = ::LETTER / zoom;
  const String text = VIEWS::numbered(ROLL::sections(), Integer(first));
  GUI::set(page, id.c_str(), GUI::Text{text});
  GUI::set(page, id.c_str(), GUI::Size{::LETTER});
  GUI::set(page, id.c_str(), GUI::Position{at.x, at.y - tall});
  GUI::set(
    page, id.c_str(),
    GUI::Extent{GUI::GET::extent(page, clef.c_str()).w, tall});
}

}  // namespace

void SOUND::VIEWS::ROLL::STAFF::SIGNS::headed(
  GUI::Handle page, Flag wanted, Float zoom) {
  const Vector<SYSTEMS::System> &table = SYSTEMS::GET::systems();
  ::build(page, wanted ? table.size() : 0);
  for (Whole system = ::LATER; system < ::stood(); ++system) {
    for (Whole at = 0; at < ::CLEFS; ++at)
      ::copied(page, clef(at), clef(at, system), table[system].top);
    ::numbered(page, system, table[system].first, zoom);
  }
}
