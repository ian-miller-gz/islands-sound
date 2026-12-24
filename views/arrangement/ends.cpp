// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../../kind.hpp"
#include "arrangement.internal.hpp"
#include "bands.internal.hpp"
#include "boxes.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;

constexpr STRING::Hot WESTED = "endwest";
constexpr STRING::Hot EASTED = "endeast";
constexpr STRING::Hot GRIPPED = "grip";

constexpr Float SLIM = 0.5f;

struct Kept {
  Flag hung = false, shown = false;
  Whole kind = NONE;
  Float wide = 0.0f, deep = 0.0f, across = 0.0f;
  auto operator==(const Kept &) const -> Flag = default;
};
VIEWS::Lasting<Vector<Kept>> kept;

void hung(GUI::Handle page, const String &id, const String &end) {
  BOARDS::place(page, id.c_str(), "node", end, {}, {});
  GUI::set(page, end.c_str(), GUI::Depth{VIEWS::ARRANGEMENT::RAISED});
}

auto keyed(const Box &box) -> Kept {
  if (!VIEWS::ARRANGEMENT::gripped(box.frames)) return {.hung = true};
  return {
    true,
    true,
    box.kind,
    VIEWS::ARRANGEMENT::GRIP * ::SLIM / VIEWS::ARRANGEMENT::scaled(),
    VIEWS::ARRANGEMENT::inlaid(box.band),
    VIEWS::ARRANGEMENT::across(box.frames)};
}

void placed(
  GUI::Handle page, const String &end, const Kept &now, const String &worn,
  Float west) {
  GUI::set(page, end.c_str(), GUI::Visibility{now.shown});
  if (!now.shown) return;
  GUI::set(page, end.c_str(), GUI::Style{worn.c_str()});
  GUI::set(page, end.c_str(), GUI::Extent{now.wide, now.deep});
  GUI::set(page, end.c_str(), GUI::Position{west, 0.0f});
}

void handed(GUI::Handle page, Whole row, const Box &box) {
  const Kept now = ::keyed(box);
  if (::kept()[row] == now) return;
  const String id =
    GUI::SAC::SEAT::named(VIEWS::ARRANGEMENT::board().c_str(), row);
  const String west = id + "." + ::WESTED, east = id + "." + ::EASTED;
  if (!::kept()[row].hung) {
    ::hung(page, id, west);
    ::hung(page, id, east);
  }
  const String worn = VIEWS::ARRANGEMENT::gripped(box);
  ::placed(page, west, now, worn, 0.0f);
  ::placed(page, east, now, worn, now.across - now.wide);
  ::kept()[row] = now;
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::gripped(const Box &box) -> String {
  return String(::GRIPPED) + KIND::spoken(box.kind);
}

void SOUND::VIEWS::ARRANGEMENT::ends(const Vector<Box> &stand) {
  const GUI::Handle page = VIEWS::document();
  ::kept.renewed();
  ::kept().resize(stand.size());
  const Sight seen = sight();
  for (Whole row = 0; row < stand.size(); ++row)
    if (within(seen, stand[row])) ::handed(page, row, stand[row]);
}
