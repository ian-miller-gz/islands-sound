// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "../views.letters.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

constexpr STRING::Hot ROWS = "params.rows";
constexpr STRING::Hot TITLE = "rig.title";

void ground(
  GUI::Handle page, const String &cell, const RACK::Band &band, Flag shown) {
  const String id = cell + "." + RACK::GROUND;
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
  if (!shown) return;
  const Float pitch = GUI::GET::pitch(page, ::ROWS);
  const Float deep = band.closes ? pitch : pitch + GUI::GET::pad(page, ::ROWS);
  const Float wide = GUI::GET::measured(page, cell.c_str()).w;
  GUI::set(page, id.c_str(), GUI::Style{band.dress});
  GUI::set(page, id.c_str(), GUI::Extent{wide, deep});
}

void title(
  GUI::Handle page, const String &cell, const RACK::Band &band, Flag shown) {
  const String id = cell + "." + RACK::TITLED;
  GUI::set(page, id.c_str(), GUI::Visibility{shown && band.opens});
  if (!shown || !band.opens) return;
  const String cut = VIEWS::LETTERS::cropped(
    band.title, GUI::GET::extent(page, ::TITLE).w,
    GUI::GET::size(page, ::TITLE));
  GUI::set(page, id.c_str(), GUI::Text{cut});
  GUI::TIP::note(page, id.c_str(), cut == band.title ? String() : band.title);
}

void cell(
  GUI::Handle page, const String &seat, const RACK::Plan &plan,
  const RACK::Band &band, Whole place) {
  const String id = RACK::celled(seat, place);
  const Flag held = place < band.cells.size();
  const Float west = plan.gutter + Float(place) * plan.wide;
  if (place > 0) {
    GUI::set(page, id.c_str(), GUI::Visibility{held});
    GUI::set(page, id.c_str(), GUI::Position{west, 0.0f});
    GUI::set(
      page, id.c_str(), GUI::Extent{plan.wide, GUI::GET::pitch(page, ::ROWS)});
  }
  if (!held) return;
  const RACK::Row &row = plan.rows[band.cells[place]];
  if (RACK::head(row)) return RACK::crown(page, id, row);
  RACK::Standing standing = RACK::read(row);
  RACK::show(
    page, id, row, standing,
    {.column = plan.column,
     .west = place > 0 ? 0.0f : west,
     .wide = plan.wide});
  RACK::turn(page, id, row, standing);
  RACK::door(page, id, row, standing);
}

}  // namespace

void SOUND::VIEWS::RACK::lay(
  GUI::Handle page, const String &cell, const Plan &plan, const Band &band) {
  const Flag panelled = band.dress != nullptr;
  ::ground(page, cell, band, panelled);
  ::title(page, cell, band, panelled && plan.gutter > 0.0f);
  for (Whole place = 0; place < ABREAST; ++place)
    ::cell(page, cell, plan, band, place);
}
