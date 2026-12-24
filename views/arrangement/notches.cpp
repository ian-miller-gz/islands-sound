// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "arrangement.internal.hpp"
#include "bands.internal.hpp"
#include "notches.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;

constexpr STRING::Hot NOTCHED = "notch";
constexpr STRING::Hot PANEL = "panel";

struct Kept {
  Vector<Whole> at;
  Float scale = 0.0f, deep = 0.0f;
  auto operator==(const Kept &) const -> Flag = default;
};

struct Row {
  Whole stood = 0;
  Kept kept;
};
VIEWS::Lasting<Vector<Row>> rows;

void bare(GUI::Handle page, Whole row, const String &id) {
  BOARDS::sweep(page, id.c_str(), 0, ::rows()[row].stood);
  ::rows()[row] = {};
}

void seated(GUI::Handle page, Whole row, const String &id, Whole wanted) {
  for (Whole mark = ::rows()[row].stood; mark < wanted; ++mark) {
    const String notch = GUI::SAC::SEAT::named(id.c_str(), mark);
    BOARDS::place(page, id.c_str(), ::PANEL, notch, {}, {});
    GUI::set(page, notch.c_str(), GUI::Style{::NOTCHED});
  }
  BOARDS::sweep(page, id.c_str(), wanted, ::rows()[row].stood);
  ::rows()[row].stood = wanted;
}

void placed(GUI::Handle page, const String &id, const Kept &now) {
  for (Whole mark = 0; mark < now.at.size(); ++mark) {
    const String notch = GUI::SAC::SEAT::named(id.c_str(), mark);
    GUI::set(
      page, notch.c_str(),
      GUI::Position{VIEWS::ARRANGEMENT::across(now.at[mark]), 0.0f});
    GUI::set(
      page, notch.c_str(),
      GUI::Extent{VIEWS::ARRANGEMENT::HAIR / now.scale, now.deep});
  }
}

void marked(GUI::Handle page, Whole row, const Box &box) {
  const String id =
    GUI::SAC::SEAT::named(VIEWS::ARRANGEMENT::board().c_str(), row);
  if (!VIEWS::ARRANGEMENT::sketched(box.band)) return ::bare(page, row, id);
  const Kept now = {
    VIEWS::ARRANGEMENT::marks(box), VIEWS::ARRANGEMENT::scaled(),
    VIEWS::ARRANGEMENT::inlaid(box.band)};
  if (::rows()[row].kept == now) return;
  ::seated(page, row, id, now.at.size());
  ::placed(page, id, now);
  ::rows()[row].kept = now;
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::SHED::notches() {
  const GUI::Handle page = VIEWS::document();
  ::rows.renewed();
  for (Whole row = 0; row < ::rows().size(); ++row)
    BOARDS::sweep(
      page, GUI::SAC::SEAT::named(board().c_str(), row).c_str(), 0,
      ::rows()[row].stood);
  ::rows().clear();
}

void SOUND::VIEWS::ARRANGEMENT::notches(const Vector<Box> &stand) {
  const GUI::Handle page = VIEWS::document();
  ::rows.renewed();
  ::rows().resize(stand.size());
  const Sight seen = sight();
  for (Whole row = 0; row < stand.size(); ++row)
    if (within(seen, stand[row])) ::marked(page, row, stand[row]);
}
