// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <utility>

#include "../commands.hpp"
#include "views.automate.pick.hpp"
#include "views.split.hpp"

namespace {
using namespace SOUND;
using VIEWS::AUTOMATE::Row;

constexpr STRING::Hot PLATE = "automate", ROWS = "automate.rows";
constexpr STRING::Hot HEAD = "rowhead", PLAIN = "row";
constexpr Float WIDE = 240.0f, FRAME = 12.0f;
constexpr Whole MOST = 16;

struct Raised {
  Whole track = NONE, lane = NONE;
  Vector<Row> rows;
  Flag fresh = false;
};
VIEWS::WINDOWS::Each<Raised> raised;

void lower(GUI::Handle page) {
  GUI::set(page, ::PLATE, GUI::Visibility{false});
  ::raised() = {};
}

void stated(GUI::Handle page) {
  const Vector<Row> &rows = ::raised().rows;
  GUI::set(page, ::ROWS, GUI::Rows{rows.size()});
  const Whole first = GUI::GET::first(page, ::ROWS);
  for (Whole at = 0; first + at < rows.size(); ++at) {
    const String cell = std::format("{}.{}", ::ROWS, at);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    const Row &row = rows[first + at];
    GUI::set(page, cell.c_str(), GUI::Text{row.text});
    GUI::set(page, cell.c_str(), GUI::Style{row.head ? ::HEAD : ::PLAIN});
  }
}

void stand(GUI::Handle page) {
  const Float step =
    GUI::GET::pitch(page, ::ROWS) + GUI::GET::pad(page, ::ROWS);
  const Whole shown = std::min(::raised().rows.size(), ::MOST);
  const GUI::Extent size = {::WIDE, ::FRAME + Float(shown) * step};
  const GUI::Extent field = GUI::GET::measured(page, "root");
  const GUI::Position spot = GUI::GET::spot(page);
  GUI::set(page, ::PLATE, size);
  GUI::set(
    page, ::PLATE,
    GUI::Position{
      std::clamp(spot.x, 0.0f, std::max(field.w - size.w, 0.0f)),
      std::clamp(spot.y, 0.0f, std::max(field.h - size.h, 0.0f))});
  GUI::set(page, ::PLATE, GUI::Visibility{true});
}

void take(GUI::Handle page) {
  const Whole at = GUI::GET::cursor(page, ::ROWS);
  const Raised held = ::raised();
  if (at >= held.rows.size() || held.rows[at].head) return;
  ::lower(page);
  const Address &address = held.rows[at].address;
  if (address.node.empty())
    COMMANDS::AUTOMATE::loose(held.track, held.lane);
  else
    COMMANDS::AUTOMATE::aim(held.track, held.lane, address);
}

}  // namespace

void SOUND::VIEWS::AUTOMATE::pick(Whole track, Whole lane) {
  const GUI::Handle page = SPLIT::home();
  ::raised() = {
    .track = track, .lane = lane, .rows = listed(track, lane), .fresh = true};
  ::stand(page);
  ::stated(page);
}

void SOUND::VIEWS::AUTOMATE::picking() {
  const GUI::Handle page = SPLIT::home();
  if (page == GUI::NONE || !GUI::GET::visibility(page, ::PLATE)) return;
  ::stated(page);
  if (std::exchange(::raised().fresh, false)) return;
  if (GUI::GET::activated(page, ::ROWS)) return ::take(page);
  if (VIEWS::escaped() || VIEWS::elsewhere("", ::PLATE)) ::lower(page);
}
