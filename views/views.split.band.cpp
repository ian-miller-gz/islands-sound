// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../graph.hpp"
#include "views.internal.hpp"
#include "views.split.hpp"
#include "views.split.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::SPLIT::SHUT;

template <typename Test>
auto row(Test test) -> Whole {
  const Vector<VIEWS::View> &units = VIEWS::roster();
  for (Whole at = 0; at < units.size(); ++at)
    if (!units[at].panel && test(units[at])) return at;
  return NONE;
}

auto below() -> Whole & {
  static VIEWS::WINDOWS::Each<Whole> at{
    ::row([](const VIEWS::View &unit) { return unit.opening; })};
  return at();
}

}  // namespace

auto SOUND::VIEWS::SPLIT::open() -> Flag {
  const GUI::Handle page = sheet();
  const Float bar = GUI::GET::extent(page, BAR).h;
  const Float least = GUI::GET::extent(page, BAND).h;
  return height() > ::SHUT && height() - bar - least >= least;
}

auto SOUND::VIEWS::SPLIT::lower() -> Whole { return open() ? ::below() : NONE; }

auto SOUND::VIEWS::SPLIT::choose(const String &name) -> Flag {
  const Whole at =
    ::row([&name](const VIEWS::View &unit) { return name == unit.name; });
  if (at == NONE) return false;
  ::below() = at;
  focus(BELOW);
  return true;
}
