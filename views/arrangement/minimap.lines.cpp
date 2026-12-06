// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../../timeline.hpp"
#include "../views.internal.hpp"
#include "../views.swatch.hpp"
#include "arrangement.internal.hpp"
#include "minimap.hpp"
#include "minimap.laid.hpp"

namespace {
using namespace SOUND;
namespace ARRANGED = SOUND::VIEWS::ARRANGEMENT;
namespace LAID = SOUND::VIEWS::ARRANGEMENT::MINIMAP::LAID;

constexpr STRING::Hot GROUND = "ink";
constexpr STRING::Hot RUN = "run";
constexpr STRING::Hot BARE = "clear";
constexpr Float SHARE = 0.5f;
constexpr Float CAP = 6.0f;
constexpr Float FLOOR = 0.35f;
constexpr Float LEDGE = 3.0f;
constexpr Float HALF = 0.5f;
constexpr Float ORIGIN = 0.0f;
constexpr Whole UNWORN = NONE - 1;

VIEWS::Sided<Vector<Whole>> worn;

auto deep() -> Float {
  return GUI::GET::measured(VIEWS::document(), ARRANGED::map().c_str()).h -
         ::LEDGE * 2.0f;
}

void build(GUI::Handle page, const Vector<LAID::Trace> &lines) {
  const String bed = ARRANGED::map() + "." + ::GROUND;
  Vector<Whole> &inks = ::worn();
  const Whole stood = inks.size();
  if (stood == 0 && !lines.empty())
    BOARDS::place(page, ARRANGED::map().c_str(), "panel", bed, {}, {});
  BOARDS::sweep(page, bed.c_str(), lines.size(), stood);
  inks.resize(std::min(stood, lines.size()));
  for (Whole line = stood; line < lines.size(); ++line) {
    const String id = GUI::SAC::SEAT::named(bed.c_str(), line);
    BOARDS::place(page, bed.c_str(), "panel", id, {}, {});
    GUI::set(page, id.c_str(), GUI::Style{::BARE});
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::DOWN});
    BOARDS::place(page, id.c_str(), "stroke", id + "." + ::RUN, {}, {});
    inks.push_back(::UNWORN);
  }
}

void laid(GUI::Handle page, const LAID::Laid &now) {
  const String bed = ARRANGED::map() + "." + ::GROUND;
  const Float row = ARRANGED::stride();
  const Float weight =
    now.zoom > ::ORIGIN ? ARRANGED::MINIMAP::width() / now.zoom : ::ORIGIN;
  for (Whole line = 0; line < now.traces.size(); ++line) {
    const LAID::Trace &one = now.traces[line];
    const String mark = GUI::SAC::SEAT::named(bed.c_str(), line);
    const String run = mark + "." + ::RUN;
    if (std::exchange(::worn()[line], one.colour) != one.colour)
      GUI::set(
        page, run.c_str(), GUI::Style{VIEWS::swatch(one.colour).c_str()});
    GUI::set(
      page, mark.c_str(),
      GUI::Position{one.at, ::LEDGE + (Float(one.track) + ::HALF) * row});
    GUI::set(page, run.c_str(), GUI::Ends{{one.run, ::ORIGIN}});
    GUI::set(page, run.c_str(), GUI::Border{weight});
  }
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::stride() -> Float {
  const Whole tracks = TIMELINE::held().tracks.size();
  return std::max(::ORIGIN, ::deep()) / Float(std::max<Whole>(tracks, 1));
}

auto SOUND::VIEWS::ARRANGEMENT::MINIMAP::width() -> Float {
  const Float row = stride();
  return std::clamp(row * ::SHARE, std::min(::FLOOR, row), ::CAP);
}

auto SOUND::VIEWS::ARRANGEMENT::MINIMAP::inks() -> const Vector<Whole> & {
  return ::worn();
}

void SOUND::VIEWS::ARRANGEMENT::MINIMAP::lines(Flag fresh) {
  const GUI::Handle page = document();
  if (fresh) ::worn().clear();
  const LAID::Laid now = LAID::survey(::deep());
  if (!LAID::moved(now, fresh)) return;
  if (now.traces.size() != ::worn().size()) ::build(page, now.traces);
  ::laid(page, now);
}
