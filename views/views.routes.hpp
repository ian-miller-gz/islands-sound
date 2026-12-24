// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.glyphs.hpp"
#include "views.hpp"

namespace SOUND::VIEWS {

constexpr STRING::Hot WARNING = GLYPH::WARNING;

struct Route {
  String channel;
  Vector<String> holders, wires;
  Flag lost = false;
};

auto routed(Whole track, Whole lane) -> Route;

auto said(const Route &route) -> String;

auto said(const Route &route, GUI::Handle page, STRING::Hot id) -> String;

}  // namespace SOUND::VIEWS
