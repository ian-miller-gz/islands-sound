// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../graph.hpp"
#include "../views.attention.hpp"
#include "graph.pick.hpp"

namespace {
using namespace SOUND;
namespace WIRED = SOUND::VIEWS::WIRED;

auto box(Whole row) -> String {
  return GUI::SAC::SEAT::named(WIRED::board().c_str(), row);
}

String owed;

void settled(GUI::Handle page) {
  const Whole row = GRAPH::at(::owed);
  if (row == NONE) return ::owed.clear();
  if (!GUI::GET::visibility(page, ::box(row).c_str())) return;
  WIRED::pick(page, ::owed);
  ::owed.clear();
}

auto grounded(GUI::Handle page) -> Flag {
  const String board = WIRED::board();
  return GUI::GET::clicked(page, board.c_str()) ||
         (GUI::GET::selected(page, board.c_str()) &&
          GUI::NGA::GET::selections(page, board.c_str()).empty());
}

}  // namespace

void SOUND::VIEWS::WIRED::unpick(GUI::Handle page) {
  for (const STRING::Cold &id :
       GUI::NGA::GET::selections(page, board().c_str()))
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Selected{false});
}

void SOUND::VIEWS::WIRED::pick(GUI::Handle page, const String &node) {
  const Whole row = GRAPH::at(node);
  if (row == NONE) return;
  unpick(page);
  GUI::NGA::set(page, ::box(row).c_str(), GUI::NGA::Selected{true});
}

void SOUND::VIEWS::WIRED::joined(const String &node) {
  ::owed = node;
  ATTENTION::aim(node);
}

void SOUND::VIEWS::WIRED::picked(GUI::Handle page) {
  if (!::owed.empty()) ::settled(page);
  if (::grounded(page)) {
    unpick(page);
    ATTENTION::aim({});
  }
  for (Whole row = 0; row < GRAPH::held().nodes.size(); ++row)
    if (GUI::GET::clicked(page, ::box(row).c_str()))
      return pick(page, GRAPH::held().nodes[row].name);
}
