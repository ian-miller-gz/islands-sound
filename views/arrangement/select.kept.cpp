// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../timeline.hpp"
#include "arrangement.internal.hpp"
#include "choice.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;

VIEWS::Sided<Vector<String>> roots;
VIEWS::Sided<Flag> early;
VIEWS::Sided<Flag> stated;
VIEWS::Sided<Vector<Whole>> wanted;

auto rooted() -> Vector<String> {
  Vector<String> names;
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    names.push_back(track.root.empty() ? track.name : track.root);
  return names;
}

auto laned(const Vector<Box> &boxes, Whole track, Whole lane) -> Whole {
  return std::ranges::count_if(boxes, [&](const Box &box) {
    return box.track == track && box.lane == lane;
  });
}

auto same(const Box &one, const Box &two) -> Flag {
  return one.lane == two.lane && one.stock == two.stock && one.at == two.at &&
         one.from == two.from && one.frames == two.frames;
}

auto found(const Vector<Box> &was, const Box &held, const Vector<Box> &laid)
  -> Whole {
  if (held.track >= ::roots().size()) return NONE;
  const Vector<String> names = ::rooted();
  const auto stands = std::ranges::find(names, ::roots()[held.track]);
  if (stands == names.end()) return NONE;
  const Whole track = stands - names.begin();
  Whole reshaped = NONE;
  for (Whole row = 0; row < laid.size(); ++row) {
    if (laid[row].track != track || laid[row].lane != held.lane) continue;
    if (::same(laid[row], held)) return row;
    if (laid[row].placement == held.placement && laid[row].stock == held.stock)
      reshaped = row;
  }
  const Flag counted =
    ::laned(was, held.track, held.lane) == ::laned(laid, track, held.lane);
  return counted ? reshaped : NONE;
}

void restated(const Vector<Whole> &rows, Whole count) {
  const GUI::Handle page = VIEWS::document();
  const String board = VIEWS::ARRANGEMENT::board();
  for (Whole row = 0; row < count; ++row)
    GUI::NGA::set(
      page, GUI::SAC::SEAT::named(board.c_str(), row).c_str(),
      GUI::NGA::Selected{std::ranges::find(rows, row) != rows.end()});
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::keeping() { ::early() = true; }

void SOUND::VIEWS::ARRANGEMENT::choosing(const Vector<Whole> &rows) {
  if (!::early()) return;
  ::stated() = true;
  ::wanted() = rows;
}

void SOUND::VIEWS::ARRANGEMENT::kept(
  const Vector<Box> &was, const Vector<Whole> &rows) {
  const Vector<Box> &laid = boxes();
  if (::stated()) {
    ::restated(::wanted(), laid.size());
  } else if (was != laid && !rows.empty()) {
    Vector<Whole> stand;
    for (const Whole row : rows)
      if (row < was.size())
        if (const Whole now = ::found(was, was[row], laid); now != NONE)
          stand.push_back(now);
    ::restated(stand, laid.size());
  }
  ::early() = ::stated() = false;
  ::roots() = ::rooted();
}
