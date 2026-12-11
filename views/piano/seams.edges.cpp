// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "piano.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot INKED = "seamline";
constexpr Float NORTH = 0.0f;
constexpr Float HALF = 0.5f;
constexpr Float STILL = 0.0f;

struct Hair {
  Float x = 0.0f, y = 0.0f, h = 0.0f;
};

auto flushed(const Vector<Whole> &flush, Whole at) -> Flag {
  return std::find(flush.begin(), flush.end(), at) != flush.end();
}

void haired(Vector<::Hair> &hairs, Whole pulses, Flag parted, Float scale) {
  const VIEWS::ROLL::SYSTEMS::Place at = VIEWS::ROLL::SYSTEMS::placed(pulses);
  const Float deep = VIEWS::ROLL::ROWS::deep();
  if (!parted) return hairs.push_back({at.x, at.y + ::NORTH, deep});
  const Float mark = VIEWS::ROLL::SEAMS::MARK / scale;
  const Float top = deep * ::HALF - mark * ::HALF;
  hairs.push_back({at.x, at.y + ::NORTH, top});
  hairs.push_back({at.x, at.y + top + mark, deep - top - mark});
}

auto haired(const Vector<Whole> &flush) -> Vector<::Hair> {
  const Vector<VIEWS::ROLL::Span> lit = VIEWS::ROLL::spans();
  const Float scale =
    VIEWS::ROLL::scaled() > ::STILL ? VIEWS::ROLL::scaled() : 1.0f;
  Vector<::Hair> hairs;
  for (const VIEWS::ROLL::Span &span : lit) {
    ::haired(hairs, span.opens, ::flushed(flush, span.opens), scale);
    ::haired(hairs, span.closes, ::flushed(flush, span.closes), scale);
  }
  return hairs;
}

auto weight(GUI::Handle page) -> Float {
  const Float border = GUI::GET::style(page, ::INKED).border;
  const Float scale = VIEWS::ROLL::scaled();
  return scale > ::STILL ? border / scale : border;
}

}  // namespace

void SOUND::VIEWS::ROLL::SEAMS::built(
  GUI::Handle page, const String &bed, Whole count, Whole &stood,
  STRING::Hot kind, STRING::Hot dress) {
  if (count != 0 && !GUI::GET::visibility(page, bed.c_str()))
    BOARDS::place(page, VIEWS::ROLL::board().c_str(), "panel", bed, {}, {});
  BOARDS::sweep(page, bed.c_str(), count, stood);
  for (Whole row = stood; row < count; ++row) {
    const String id = GUI::SAC::SEAT::named(bed.c_str(), row);
    BOARDS::place(page, bed.c_str(), kind, id, {}, {});
    GUI::set(page, id.c_str(), GUI::Style{dress});
    GUI::set(page, id.c_str(), GUI::Depth{VIEWS::ROLL::CREST});
  }
  stood = count;
}

void SOUND::VIEWS::ROLL::SEAMS::bared(
  GUI::Handle page, const String &bed, Whole &stood) {
  if (stood == 0) return;
  BOARDS::sweep(page, bed.c_str(), 0, stood);
  BOARDS::drop(page, bed);
  stood = 0;
}

void SOUND::VIEWS::ROLL::SEAMS::lined(
  GUI::Handle page, const Vector<Whole> &flush, Whole &stood) {
  const String bed = VIEWS::ROLL::board() + "." + SEAMS::EDGE;
  const Vector<::Hair> hairs = ::haired(flush);
  built(page, bed, hairs.size(), stood, "stroke", ::INKED);
  const Float weight = ::weight(page);
  for (Whole hair = 0; hair < hairs.size(); ++hair) {
    const String id = GUI::SAC::SEAT::named(bed.c_str(), hair);
    GUI::set(page, id.c_str(), GUI::Position{hairs[hair].x, hairs[hair].y});
    GUI::set(page, id.c_str(), GUI::Ends{{::NORTH, hairs[hair].h}});
    GUI::set(page, id.c_str(), GUI::Border{weight});
  }
}
