// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../kind.hpp"
#include "../lane/lane.mark.hpp"
#include "../views.split.regions.hpp"
#include "arranger.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::SPLIT::BELOW;
using VIEWS::SPLIT::UPPER;

constexpr STRING::Hot SESSION = "session";

struct Paged {
  Whole paging[std::size(VIEWS::SPLIT::REGIONS)] = {NONE, NONE};
  Flag seen[std::size(VIEWS::SPLIT::REGIONS)] = {true, false};
};
VIEWS::WINDOWS::Each<Paged> paged;

}  // namespace

auto SOUND::VIEWS::ARRANGER::region() -> Whole {
  return VIEWS::document() == SPLIT::second() ? BELOW : UPPER;
}

auto SOUND::VIEWS::ARRANGER::turned() -> Whole {
  return ::paged().paging[region()];
}

auto SOUND::VIEWS::ARRANGER::paged(Whole region) -> Whole {
  return ::paged().paging[region];
}

auto SOUND::VIEWS::ARRANGER::turned(Whole region, Whole kind) -> Flag {
  if (kind != NONE && !LANE::editable(kind)) return false;
  ::paged().paging[region] = kind;
  ::paged().seen[region] = true;
  return true;
}

auto SOUND::VIEWS::ARRANGER::turned(Whole kind) -> Flag {
  return turned(region(), kind);
}

auto SOUND::VIEWS::ARRANGER::seen(Whole region) -> Flag {
  return ::paged().seen[region];
}

auto SOUND::VIEWS::ARRANGER::spoken() -> STRING::Hot {
  return spoken(region());
}

auto SOUND::VIEWS::ARRANGER::spoken(Whole region) -> STRING::Hot {
  const Whole page = ::paged().paging[region];
  return page == NONE ? ::SESSION : KIND::spoken(page);
}
