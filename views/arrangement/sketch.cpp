// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <utility>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../../inventory.hpp"
#include "../views.ends.hpp"
#include "arrangement.internal.hpp"
#include "bands.internal.hpp"
#include "sketch.fades.hpp"
#include "sketch.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;
using VIEWS::ARRANGEMENT::Pip;

constexpr STRING::Hot GROUND = "ink";
constexpr STRING::Hot INKED = "sketch";

struct Kept {
  Whole stock = NONE, stirred = NONE, from = 0, held = 0, length = 0;
  Float wide = 0.0f, deep = 0.0f;
  auto operator==(const Kept &) const -> Flag = default;
};

struct Row {
  Whole stood = 0;
  Flag bedded = false;
  Kept kept;
};
VIEWS::Lasting<Vector<Row>> rows;

auto ground(const String &box) -> String { return box + "." + ::GROUND; }

void bare(GUI::Handle page, Whole row, const String &bed) {
  const Row was = std::exchange(::rows()[row], {});
  if (was.stood != 0) BOARDS::sweep(page, bed.c_str(), 0, was.stood);
  if (was.bedded) BOARDS::drop(page, bed);
}

auto keyed(const Box &box) -> Kept {
  return {
    box.stock,
    INVENTORY::stirred(box.stock),
    box.from,
    box.kind == KIND::AUDIO ? VIEWS::ARRANGEMENT::SKETCH::covered(box)
                            : VIEWS::ARRANGEMENT::stocked(box, box.frames),
    VIEWS::ENDS::length(box.stock),
    VIEWS::ARRANGEMENT::across(box.frames),
    VIEWS::ARRANGEMENT::inlaid(box.band)};
}

void seated(GUI::Handle page, Whole row, const String &id, Whole wanted) {
  const String bed = ::ground(id);
  if (!::rows()[row].bedded) {
    BOARDS::place(page, id.c_str(), "panel", bed, {}, {});
    ::rows()[row].bedded = true;
  }
  for (Whole mark = ::rows()[row].stood; mark < wanted; ++mark) {
    const String pip = GUI::SAC::SEAT::named(bed.c_str(), mark);
    BOARDS::place(page, bed.c_str(), "panel", pip, {}, {});
    GUI::set(page, pip.c_str(), GUI::Style{::INKED});
  }
  BOARDS::sweep(page, bed.c_str(), wanted, ::rows()[row].stood);
  ::rows()[row].stood = wanted;
}

void inked(GUI::Handle page, Whole row, const Box &box) {
  const String id =
    GUI::SAC::SEAT::named(VIEWS::ARRANGEMENT::board().c_str(), row);
  const String bed = ::ground(id);
  if (!VIEWS::ARRANGEMENT::sketched(box.band)) return ::bare(page, row, bed);
  const Kept now = ::keyed(box);
  if (::rows()[row].kept == now) return;
  ::rows()[row].kept = now;
  const Vector<Pip> marks = VIEWS::ARRANGEMENT::pips(box);
  ::seated(page, row, id, marks.size());
  for (Whole mark = 0; mark < marks.size(); ++mark) {
    const String pip = GUI::SAC::SEAT::named(bed.c_str(), mark);
    GUI::set(
      page, pip.c_str(),
      GUI::Position{marks[mark].at * now.wide, marks[mark].down * now.deep});
    GUI::set(
      page, pip.c_str(),
      GUI::Extent{marks[mark].run * now.wide, marks[mark].deep * now.deep});
  }
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::sketch(SHELL::Session &session) {
  const Vector<Box> &laid = boxes();
  for (Whole row = 0; row < laid.size(); ++row) {
    const Vector<Pip> marks = pips(laid[row]);
    Float deepest = 0.0f;
    for (const Pip &mark : marks) deepest = std::max(deepest, mark.deep);
    session.print(
      std::format(
        "sketch {} marks {} deepest {:.2f}", row, marks.size(), deepest));
  }
  fades(session);
}

void SOUND::VIEWS::ARRANGEMENT::SHED::sketch() {
  const GUI::Handle page = VIEWS::document();
  if (::rows.renewed()) return;
  for (Whole row = 0; row < ::rows().size(); ++row)
    ::bare(page, row, ::ground(GUI::SAC::SEAT::named(board().c_str(), row)));
}

void SOUND::VIEWS::ARRANGEMENT::sketch(const Vector<Box> &stand) {
  const GUI::Handle page = VIEWS::document();
  ::rows.renewed();
  ::rows().resize(stand.size());
  const Sight seen = sight();
  for (Whole row = 0; row < stand.size(); ++row)
    if (within(seen, stand[row])) ::inked(page, row, stand[row]);
  fades(stand);
}
