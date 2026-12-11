// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <sstream>

#include "views.split.internal.hpp"
#include "views.tools.hpp"

namespace {
using namespace SOUND;

constexpr char BLANK = ' ';
constexpr Whole UNSEEN = 0;
constexpr STRING::Hot PLATES[] = {
  "graph.browse", "graph.catalog", "lane.mapping", "lane.numbers"};

VIEWS::WINDOWS::Each<Flag> gripped;

auto depth(const String &line) -> Whole {
  return line.find_first_not_of(::BLANK);
}

auto read() -> Vector<String> {
  const Vector<Byte> &bytes = VIEWS::SPLIT::layout();
  std::istringstream file(String(bytes.begin(), bytes.end()));
  Vector<String> ids;
  Whole root = NONE;
  for (String line; std::getline(file, line);) {
    String kind, id;
    std::istringstream fields(line);
    if (!(fields >> kind >> id)) continue;
    const Whole at = ::depth(line);
    if (root != NONE && at <= root) break;
    if (root != NONE) ids.push_back(id);
    if (id == VIEWS::TOOLS::HANDLE) root = at;
  }
  return ids;
}

auto inside(GUI::Handle page, STRING::Hot id, GUI::Position spot) -> Flag {
  if (!GUI::GET::visibility(page, id)) return false;
  const GUI::Position at = GUI::GET::origin(page, id);
  const GUI::Extent size = GUI::GET::measured(page, id);
  return size.w > ::UNSEEN && spot.x >= at.x && spot.x < at.x + size.w &&
         spot.y >= at.y && spot.y < at.y + size.h;
}

void held(GUI::Handle page) {
  if (!GUI::GET::held(page)) ::gripped() = false;
  for (const GUI::Event &event : GUI::GET::events(page))
    if (
      event.kind == GUI::Event::PRESSED &&
      String(event.id) == VIEWS::TOOLS::HANDLE)
      ::gripped() = true;
}

}  // namespace

auto SOUND::VIEWS::TOOLS::over() -> Flag {
  const GUI::Handle page = TOOLS::page();
  if (page == GUI::NONE) return false;
  ::held(page);
  const GUI::Position spot = GUI::GET::spot(page);
  if (::gripped() || ::inside(page, HANDLE, spot)) return true;
  if (::inside(page, PALETTE, spot)) return true;
  for (STRING::Hot plate : ::PLATES)
    if (::inside(page, plate, spot)) return true;
  return false;
}

auto SOUND::VIEWS::TOOLS::holds(STRING::Hot id) -> Flag {
  static const Vector<String> ids = ::read();
  return std::ranges::find(ids, String(id)) != ids.end();
}
