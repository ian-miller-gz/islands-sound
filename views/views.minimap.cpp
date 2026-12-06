// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../boards.hpp"
#include "../transport.hpp"
#include "views.internal.hpp"
#include "views.minimap.hpp"

namespace {
using namespace SOUND;
namespace MINIMAP = VIEWS::MINIMAP;

constexpr STRING::Hot TAGGED = "tagflag";
constexpr STRING::Hot LOOPED = "cycle";
constexpr STRING::Hot CYCLED = "cycleflag";
constexpr STRING::Hot ENDED = "endflag";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot PLATE = "panel";
constexpr Float RAISED = 1.0f;

using Rig = void (*)(const String &mark);

struct Seat {
  String map;
  Whole tags = 0, loops = 0;
  Flag stood = false;
};

VIEWS::Sided<Vector<Seat>> seats;
VIEWS::Sided<Whole> born;

void place(const String &map, const String &id, STRING::Hot dress) {
  const GUI::Handle page = VIEWS::document();
  BOARDS::place(page, map.c_str(), ::PLATE, id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{dress});
  GUI::set(page, id.c_str(), GUI::Depth{::RAISED});
  GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::DOWN});
}

void tagged(const String &mark) { MINIMAP::fly(mark, false, ::TAGGED); }

void looped(const String &mark) {
  const String close = mark + MINIMAP::CLOSE;
  GUI::NODES::create(VIEWS::document(), mark.c_str(), ::PLATE, close.c_str());
  MINIMAP::fly(mark, false, ::CYCLED);
  MINIMAP::fly(close, true, ::CYCLED);
}

auto seated(const String &map) -> Seat & {
  if (VIEWS::reborn(::born())) ::seats().clear();
  for (Seat &one : ::seats())
    if (one.map == map) return one;
  ::seats().push_back(Seat{map});
  return ::seats().back();
}

void stand(Seat &seat) {
  if (seat.stood) return;
  for (STRING::Hot side : {VIEWS::OPENED, VIEWS::CLOSED}) {
    const String id = MINIMAP::named(seat.map, side);
    ::place(seat.map, id, ::ENDED);
    MINIMAP::fly(id, side == VIEWS::CLOSED, ::ENDED);
  }
  ::place(seat.map, MINIMAP::named(seat.map, MINIMAP::HEAD), ::MARKED);
  seat.stood = true;
}

void counted(
  Seat &seat, STRING::Hot kind, STRING::Hot dress, Rig rig, Whole &stood,
  Whole count) {
  const GUI::Handle page = VIEWS::document();
  for (Whole at = count; at < stood; ++at)
    GUI::NODES::remove(page, MINIMAP::numbered(seat.map, kind, at).c_str());
  for (Whole at = stood; at < count; ++at) {
    const String id = MINIMAP::numbered(seat.map, kind, at);
    ::place(seat.map, id, dress);
    rig(id);
  }
  stood = count;
}

}  // namespace

void SOUND::VIEWS::marked(const String &map, Placed placed) {
  Seat &seat = ::seated(map);
  ::stand(seat);
  const Setting &setting = TRANSPORT::held();
  ::counted(seat, TAG, ::TAGGED, ::tagged, seat.tags, setting.tags.size());
  ::counted(seat, CYCLE, ::LOOPED, ::looped, seat.loops, setting.loops.size());
  MINIMAP::lay(map, placed, setting);
}
