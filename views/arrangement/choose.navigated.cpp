// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../lane/lane.scope.hpp"
#include "choice.internal.hpp"

namespace {
using namespace SOUND;
namespace ARRANGEMENT = SOUND::VIEWS::ARRANGEMENT;
namespace LANE = SOUND::VIEWS::LANE;

struct Where {
  LANE::Mark mark;
  Whole clip = NONE;
  auto operator==(const Where &) const -> Bool = default;
};

struct Seen {
  Where where;
  Vector<Whole> rows;
};

VIEWS::Lasting<Seen> seen;

auto navigation() -> Where {
  const LANE::Mark mark = LANE::marked();
  if (mark.lane == NONE) return {};
  return {mark, LANE::scoped(mark)};
}

auto wanted(const Where &where) -> Vector<Whole> {
  if (where.clip == NONE) return {};
  const Whole row =
    ARRANGEMENT::rowed(where.mark.track, where.mark.lane, where.clip);
  return row == NONE ? Vector<Whole>{} : Vector<Whole>{row};
}

void scoped(const ARRANGEMENT::Box &box) {
  const LANE::Mark mark = {box.track, box.lane, box.kind};
  LANE::mark(box.track, box.lane);
  LANE::scope(LANE::faced(mark), box.placement);
  VIEWS::ATTENTION::viewed().clip = box.placement;
}

void unscoped(const Where &where) {
  LANE::unscope(where.mark);
  VIEWS::ATTENTION::viewed().clip = NONE;
}

void handed(const Where &where, const Vector<Whole> &rows) {
  const Vector<ARRANGEMENT::Box> &laid = ARRANGEMENT::boxes();
  if (rows.size() == 1 && rows.front() < laid.size())
    return ::scoped(laid[rows.front()]);
  if (where.clip != NONE) ::unscoped(where);
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::navigated() {
  ::seen.renewed();
  const ::Where where = ::navigation();
  Vector<Whole> rows = chosen();
  if (rows != ::seen().rows) {
    ::handed(where, rows);
  } else if (where != ::seen().where) {
    const Vector<Whole> want = ::wanted(where);
    if (rows != want) chosen(rows = want);
  }
  ::seen() = {::navigation(), rows};
}
