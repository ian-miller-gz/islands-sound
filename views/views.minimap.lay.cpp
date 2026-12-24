// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "views.cycle.hpp"
#include "views.flags.hpp"
#include "views.minimap.hpp"

namespace {
using namespace SOUND;
namespace MINIMAP = VIEWS::MINIMAP;

constexpr Float HAIRLINE = 2.0f;
constexpr Float ORIGIN = 0.0f;

struct Strip {
  String map;
  VIEWS::Placed placed = nullptr;
  Float deep = 0.0f, zoom = 0.0f, hair = 0.0f;
};

void lay(const String &id, Flag shown, Float at, Float run, Float deep) {
  const GUI::Handle page = VIEWS::document();
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
  GUI::set(page, id.c_str(), GUI::Position{at, ::ORIGIN});
  GUI::set(page, id.c_str(), GUI::Extent{run, deep});
}

auto fallen(const Strip &strip, Whole pulses) -> Float {
  return strip.placed(VIEWS::framed(pulses));
}

void lay(const Strip &strip, const Vector<Tag> &tags) {
  for (Whole at = 0; at < tags.size(); ++at) {
    const String id = MINIMAP::numbered(strip.map, VIEWS::TAG, at);
    ::lay(id, true, ::fallen(strip, tags[at].at), strip.hair, strip.deep);
    MINIMAP::flown(id, false, strip.zoom, tags[at].text);
  }
}

void lay(const Strip &strip, const Vector<Span> &loops) {
  for (Whole at = 0; at < loops.size(); ++at) {
    const String id = MINIMAP::numbered(strip.map, VIEWS::CYCLE, at);
    const String close = id + MINIMAP::CLOSE;
    const Float from = ::fallen(strip, loops[at].from);
    const Float run = ::fallen(strip, loops[at].to) - from;
    ::lay(id, true, from, run, strip.deep);
    ::lay(close, true, run, ::ORIGIN, ::ORIGIN);
    MINIMAP::flown(id, false, strip.zoom, loops[at].text);
    MINIMAP::flown(close, true, strip.zoom, loops[at].text);
  }
}

void lay(const Strip &strip, const Span &ends) {
  const Flag ended = ends.to > ends.from;
  const String from = MINIMAP::named(strip.map, VIEWS::OPENED);
  const String to = MINIMAP::named(strip.map, VIEWS::CLOSED);
  ::lay(from, ended, ::fallen(strip, ends.from), strip.hair, strip.deep);
  ::lay(
    to, ended, ::fallen(strip, ends.to) - strip.hair, strip.hair, strip.deep);
  MINIMAP::flown(from, false, strip.zoom, String());
  MINIMAP::flown(to, true, strip.zoom, String());
}

}  // namespace

void SOUND::VIEWS::MINIMAP::lay(
  const String &map, Placed placed, const Setting &setting) {
  const GUI::Handle page = document();
  const Float zoom = GUI::NGA::GET::zoom(page, map.c_str()).value;
  const ::Strip strip{
    map, placed, GUI::GET::measured(page, map.c_str()).h, zoom,
    zoom > ::ORIGIN ? ::HAIRLINE / zoom : ::HAIRLINE};
  ::lay(strip, setting.tags);
  ::lay(strip, VIEWS::loops());
  ::lay(strip, setting.ends);
  ::lay(named(map, HEAD), true, placed(clock()), strip.hair, strip.deep);
}
