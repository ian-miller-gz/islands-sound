// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "piano.seams.hpp"
#include "piano.spans.hpp"
#include "piano.washes.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot INKED = "seamline", FAINT = "seamfaint";
constexpr Float NORTH = 0.0f;
constexpr Float STILL = 0.0f;

VIEWS::Sided<STRING::Hot> dressed;

struct Hair {
  Float x = 0.0f, y = 0.0f, h = 0.0f;
};

auto haired() -> Vector<::Hair> {
  Vector<::Hair> hairs;
  for (const VIEWS::ROLL::Span &span : VIEWS::ROLL::spans()) {
    const Vector<VIEWS::ROLL::SYSTEMS::Piece> pieces =
      VIEWS::ROLL::SYSTEMS::cut(span.opens, span.closes);
    const VIEWS::ROLL::SYSTEMS::Piece &west = pieces.front();
    const VIEWS::ROLL::SYSTEMS::Piece &east = pieces.back();
    hairs.push_back({west.from, west.top, west.deep});
    hairs.push_back({east.to, east.top, east.deep});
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

void SOUND::VIEWS::ROLL::SEAMS::lined(GUI::Handle page, Whole &stood) {
  const String bed = VIEWS::ROLL::board() + "." + SEAMS::EDGE;
  const Vector<::Hair> hairs = ::haired();
  const Flag editing = MODE::editing();
  const STRING::Hot dress = editing ? ::INKED : ::FAINT;
  const Flag worn = stood == hairs.size() && ::dressed() == dress;
  built(page, bed, hairs.size(), stood, "stroke", dress);
  ::dressed() = dress;
  if (hairs.empty()) return;
  GUI::set(page, bed.c_str(), GUI::Depth{editing ? ROLL::OVER : ::NORTH});
  const Float weight = ::weight(page);
  for (Whole hair = 0; hair < hairs.size(); ++hair) {
    const String id = GUI::SAC::SEAT::named(bed.c_str(), hair);
    if (!worn) GUI::set(page, id.c_str(), GUI::Style{dress});
    GUI::set(page, id.c_str(), GUI::Position{hairs[hair].x, hairs[hair].y});
    GUI::set(page, id.c_str(), GUI::Ends{{::NORTH, hairs[hair].h}});
    GUI::set(page, id.c_str(), GUI::Border{weight});
  }
}
