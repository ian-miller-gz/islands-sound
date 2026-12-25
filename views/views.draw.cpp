// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <metrics.hpp>

#include <island/graphics/backend/passes.hpp>

#include "../boards.hpp"
#include "views.draw.hpp"
#include "views.dropped.hpp"
#include "views.internal.hpp"
#include "views.overlay.hpp"
#include "views.split.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NIGHT = "night";
constexpr STRING::Hot DAY = "day";

auto ground() -> GFX::Color {
  const STRING::Hot dress = GUI::GET::theme() == GUI::DARK ? NIGHT : DAY;
  return GUI::GET::style(VIEWS::sheet(), dress).color;
}

}  // namespace

auto SOUND::VIEWS::drawn(const GFX::Viewport &viewport) -> GFX::Pass {
  GFX::Pass pass = {
    .clear = ::ground(), .viewport = viewport, .window = WINDOWS::number()};
  {
    const WINDOWS::Regional regional;
    SPLIT::draw(pass);
    DROPPED::settle();
  }
  TOOLTIPS::rows(sheet());
  METRICS::Scope span("sound.flush");
  OVERLAY::get().flush(sheet(), pass);
  return pass;
}

void SOUND::VIEWS::draw(const GFX::Viewport &viewport) {
  METRICS::gauge("sound.nodes", METRICS::Sample(BOARDS::seated()));
  METRICS::count("sound.restructured", GUI::GET::restructured(sheet()));
  Vector<GFX::Pass> passes;
  WINDOWS::frame(passes);
  passes.push_back(drawn(viewport));
  OVERLAY::get().draw(passes.back());
  GFX::PASSES::submit(std::move(passes));
}
