// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "../views.letters.hpp"
#include "../views.tooltips.hpp"
#include "bands.internal.hpp"
#include "outtakes.hpp"
#include "stroke.internal.hpp"

namespace {
using namespace SOUND;
namespace BOARD = SOUND::VIEWS::ARRANGEMENT;
namespace OUTTAKES = SOUND::VIEWS::ARRANGEMENT::OUTTAKES;
using GUI::SAC::STROKE::Gesture;
using OUTTAKES::Plate;

constexpr STRING::Hot BED = "kept";
constexpr STRING::Hot DRESSED = "outtake";
constexpr STRING::Hot CHOSEN = "outtakechosen";
constexpr STRING::Hot LABELED = "label";
constexpr STRING::Hot INKED = "boxlabel";
constexpr STRING::Hot HINTED = "outtake";
constexpr Float LETTER = 13.0f;
constexpr Float WIDE = 160.0f;

VIEWS::Sided<Vector<Plate>> shown;
VIEWS::Lasting<Whole> stood;

auto seat(Whole row) -> String {
  return GUI::SAC::SEAT::named((BOARD::board() + "." + ::BED).c_str(), row);
}

auto kept() -> Vector<Plate> {
  Vector<Plate> wanted;
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Whole band = 0;
  for (Whole track = 0; track < tracks.size(); ++track)
    for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane, ++band) {
      const auto &clips = tracks[track].lanes[lane].outtakes;
      for (Whole out = 0; out < clips.size(); ++out)
        wanted.push_back(
          {track, lane, band, out, clips[out].at, clips[out].frames,
           clips[out].stock});
    }
  return wanted;
}

void plated(GUI::Handle page, const String &ground, const String &id) {
  BOARDS::place(page, ground.c_str(), "node", id, {}, {});
  GUI::set(page, id.c_str(), GUI::Clipping{true});
  GUI::set(page, id.c_str(), GUI::Depth{BOARD::RAISED});
  VIEWS::TOOLTIPS::note(page, id, ::HINTED);
  const String label = id + "." + ::LABELED;
  BOARDS::place(
    page, id.c_str(), "label", label, {BOARD::INSET, BOARD::INSET},
    {::WIDE, ::LETTER});
  GUI::set(page, label.c_str(), GUI::Style{::INKED});
  GUI::set(page, label.c_str(), GUI::Size{::LETTER});
  GUI::set(page, label.c_str(), GUI::Depth{BOARD::RAISED});
  GUI::NGA::set(
    page, label.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
}

void build(GUI::Handle page, Whole count) {
  const String ground = BOARD::board() + "." + ::BED;
  if (::stood() == 0 && count != 0)
    BOARDS::place(page, BOARD::board().c_str(), "panel", ground, {}, {});
  BOARDS::sweep(page, ground.c_str(), count, ::stood());
  for (Whole row = ::stood(); row < count; ++row)
    ::plated(page, ground, ::seat(row));
  ::stood() = count;
}

void lettered(GUI::Handle page, const String &id, const Plate &plate) {
  const auto &clips =
    TIMELINE::held().tracks[plate.track].lanes[plate.lane].outtakes;
  const Float room = BOARD::across(plate.frames) * BOARD::scaled();
  GUI::set(
    page, (id + "." + ::LABELED).c_str(),
    GUI::Text{VIEWS::LETTERS::cropped(
      TIMELINE::called(INVENTORY::held(), clips[plate.out]),
      room - BOARD::INSET, ::LETTER)});
}

void worn(GUI::Handle page, Whole row, const Gesture &by) {
  const String id = ::seat(row);
  const Plate &plate = ::shown()[row];
  const Flag drawn =
    by.standing && OUTTAKES::pressed(by.from.at.x, by.from.at.y) == row;
  const Whole at = drawn ? OUTTAKES::landed(plate, by) : plate.at;
  const Float top = BOARD::rail(plate.band) + BOARD::depth(plate.band) -
                    BOARD::shelf(plate.band);
  GUI::set(
    page, id.c_str(), GUI::Position{BOARD::across(at), top + BOARD::INLAY});
  GUI::set(
    page, id.c_str(),
    GUI::Extent{
      BOARD::across(plate.frames),
      BOARD::SHELF - BOARD::INLAY * 2.0f - BOARD::CURB});
  GUI::set(
    page, id.c_str(),
    GUI::Style{OUTTAKES::chosen() == row ? ::CHOSEN : ::DRESSED});
  ::lettered(page, id, plate);
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::OUTTAKES::plates() -> const Vector<Plate> & {
  return ::shown();
}

void SOUND::VIEWS::ARRANGEMENT::outtakes() {
  const GUI::Handle page = VIEWS::document();
  const Gesture gesture = stroke();
  OUTTAKES::menu();
  OUTTAKES::press(gesture);
  ::stood.renewed();
  ::shown() = ::kept();
  if (::shown().size() != ::stood()) ::build(page, ::shown().size());
  for (Whole row = 0; row < ::shown().size(); ++row) ::worn(page, row, gesture);
}
