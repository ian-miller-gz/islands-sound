// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../transport.hpp"
#include "views.attention.hpp"
#include "views.recall.hpp"
#include "views.split.hpp"

namespace {
using namespace SOUND;
namespace SPLIT = SOUND::VIEWS::SPLIT;
using SOUND::VIEWS::RECALL::Layout;

struct Part {
  void (*take)(Layout &) = nullptr;
  void (*put)(const Layout &) = nullptr;
};

void lowered(Layout &layout) {
  const Whole row = SPLIT::lower();
  layout.lower = row < VIEWS::roster().size() ? VIEWS::roster()[row].name : "";
}

template <Whole region>
void hold(Layout &layout) {
  layout.held[region] = VIEWS::ATTENTION::held(region);
}

template <Whole region>
void held(const Layout &layout) {
  VIEWS::ATTENTION::hold(region, layout.held[region]);
}

void panels(Layout &layout) {
  layout.raised.clear();
  for (const VIEWS::View &unit : VIEWS::roster())
    if (unit.panel && VIEWS::raised(unit.name))
      layout.raised.emplace_back(unit.name);
}

void panelled(const Layout &layout) {
  for (const VIEWS::View &unit : VIEWS::roster())
    if (unit.panel)
      VIEWS::raise(
        unit.name, std::ranges::contains(layout.raised, String(unit.name)));
}

constexpr Part PARTS[] = {
  {[](Layout &layout) { layout.upper = VIEWS::standing(); },
   [](const Layout &layout) { VIEWS::choose(layout.upper); }},
  {::lowered, [](const Layout &layout) { SPLIT::choose(layout.lower); }},
  {::hold<SPLIT::UPPER>, ::held<SPLIT::UPPER>},
  {::hold<SPLIT::BELOW>, ::held<SPLIT::BELOW>},
  {::panels, ::panelled}};

static_assert(std::size(PARTS) == VIEWS::RECALL::RAISED + 1);
Layout taken;
Flag marks[std::size(PARTS)] = {};

}  // namespace

void SOUND::VIEWS::RECALL::take() {
  for (Whole part = 0; part < std::size(::PARTS); ++part) {
    ::PARTS[part].take(::taken);
    ::marks[part] = false;
  }
}

void SOUND::VIEWS::RECALL::acted(Whole part) {
  if (WINDOWS::current() != WINDOWS::HOME) return;
  if (TRANSPORT::acting() && part < std::size(::marks)) ::marks[part] = true;
}

void SOUND::VIEWS::RECALL::put() {
  const Whole focused = SPLIT::open() ? SPLIT::focused() : NONE;
  for (Whole part = 0; part < std::size(::PARTS); ++part) {
    if (::marks[part]) ::PARTS[part].put(::taken);
    ::marks[part] = false;
  }
  if (focused != NONE) SPLIT::focus(focused);
}
