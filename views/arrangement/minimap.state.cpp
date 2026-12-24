// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>

#include "../../timeline.hpp"
#include "../views.minimap.hpp"
#include "arrangement.internal.hpp"
#include "minimap.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;
namespace MINIMAP = SOUND::VIEWS::ARRANGEMENT::MINIMAP;

auto reach() -> Float {
  Whole end = VIEWS::ARRANGEMENT::bar();
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    for (const auto &lane : track.lanes)
      for (const ARRANGEMENT::TRACK::LANE::Clip &span : lane.clips)
        end = std::max(end, span.at + span.frames);
  return VIEWS::ARRANGEMENT::across(end);
}

auto inked() -> String {
  String text = "minimap inks";
  for (const Whole colour : MINIMAP::inks()) text += std::format(" {}", colour);
  return text;
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::minimap(SHELL::Session &session) {
  const GUI::Handle page = document();
  const String id = map();
  session.print(std::format(
    "minimap lines {} reach {:g} ratio {:g}", MINIMAP::inks().size(), ::reach(),
    RATIO));
  session.print(std::format(
    "minimap stride {:g} width {:g} writes {}", stride(), MINIMAP::width(),
    MINIMAP::writes()));
  session.print(::inked());
  session.print(std::format(
    "minimap zoom {:g} pan {:g}", GUI::NGA::GET::zoom(page, id.c_str()).value,
    GUI::NGA::GET::pan(page, id.c_str()).x));
  VIEWS::marked(session, id, across);
}
