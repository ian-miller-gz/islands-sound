// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../lane/lane.mark.hpp"
#include "arranger.internal.hpp"

namespace {
using namespace SOUND;
namespace LANE = SOUND::VIEWS::LANE;

struct Seen {
  LANE::Mark mark;
  Flag known = false;
};

VIEWS::Lasting<Seen> seen;

}  // namespace

void SOUND::VIEWS::ARRANGER::follow() {
  ::seen.renewed();
  const LANE::Mark mark = LANE::marked();
  const ::Seen was = std::exchange(::seen(), {mark, true});
  if (!was.known || mark == was.mark) return;
  const Whole region = ARRANGER::region();
  const Whole page = paged(region);
  if (page == NONE || mark.kind == NONE || mark.kind == page) return;
  turned(region, mark.kind);
}
