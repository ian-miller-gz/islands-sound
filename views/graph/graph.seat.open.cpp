// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../boards.hpp"
#include "../../kind.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot OPEN = "open";
constexpr STRING::Hot DISC = "●";

auto fill(const String &socket) -> String {
  return std::format("{}.{}", socket, ::OPEN);
}

void shown(GUI::Handle page, const String &socket) {
  const Flag resting =
    String(GUI::GET::text(page, socket.c_str())) == VIEWS::WIRED::RESTING;
  GUI::set(page, ::fill(socket).c_str(), GUI::Visibility{resting});
}

}  // namespace

void SOUND::VIEWS::WIRED::fill(
  const String &box, const String &socket, const GUI::Position &at,
  const GUI::Extent &size, Float letter, const Port &worn) {
  const GUI::Handle page = VIEWS::document();
  const String id = ::fill(socket);
  const String dress = String(::OPEN) + KIND::spoken(worn.kind);
  BOARDS::place(page, box.c_str(), "label", id, at, size);
  GUI::set(page, id.c_str(), GUI::Style{dress.c_str()});
  GUI::set(page, id.c_str(), GUI::Size{letter});
  GUI::set(page, id.c_str(), GUI::Text{::DISC});
}

void SOUND::VIEWS::WIRED::filled(const Node &node, const String &box) {
  const GUI::Handle page = VIEWS::document();
  for (Whole port = 0; port < node.ins.size(); ++port)
    ::shown(page, socket(box, IN, port));
  for (Whole port = 0; port < node.outs.size(); ++port)
    ::shown(page, socket(box, OUT, port));
}
