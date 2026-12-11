// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../../boards.hpp"
#include "systems.hpp"

namespace {
using namespace SOUND;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr STRING::Hot PANEL = "panel";
constexpr Whole LATER = 1;

auto named(const String &id, Whole piece) -> String {
  return std::format("{}.{}", id, piece);
}

void raised(
  GUI::Handle page, const String &parent, const String &id,
  const SYSTEMS::Run &run) {
  if (GUI::GET::visibility(page, id.c_str())) return;
  BOARDS::place(page, parent.c_str(), ::PANEL, id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{run.style});
  GUI::set(page, id.c_str(), GUI::Depth{run.depth});
}

}  // namespace

void SOUND::VIEWS::ROLL::SYSTEMS::hung(
  GUI::Handle page, const String &id, const Vector<Piece> &pieces,
  const Run &run) {
  for (Whole piece = ::LATER; piece < pieces.size(); ++piece) {
    const String child = ::named(id, piece);
    const Piece &one = pieces[piece];
    ::raised(page, id, child, run);
    GUI::set(
      page, child.c_str(),
      GUI::Position{
        one.from - pieces.front().from, one.top - pieces.front().top});
    GUI::set(page, child.c_str(), GUI::Extent{one.to - one.from, run.deep});
  }
  for (Whole piece = std::max(pieces.size(), ::LATER);
       GUI::GET::visibility(page, ::named(id, piece).c_str()); ++piece)
    BOARDS::drop(page, ::named(id, piece));
}
