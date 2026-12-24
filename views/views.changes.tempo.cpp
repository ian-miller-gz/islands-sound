// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>
#include <format>

#include "../history.hpp"
#include "../transport.hpp"
#include "views.changes.hpp"

namespace {
using namespace SOUND;

constexpr Whole SMOOTH = 0;
constexpr STRING::Hot KIND = "tempo";
constexpr STRING::Hot FORM = "told.changes.tempo";

Flag dialling = false;

auto fetched(const String &run, Float &value) -> Flag {
  const char *end = run.data() + run.size();
  const auto [last, fault] = std::from_chars(run.data(), end, value);
  return fault == std::errc() && last == end;
}

void turned(Whole at, Float tempo) {
  if (!::dialling) HISTORY::begin();
  ::dialling = true;
  COMMANDS::paced(at, tempo);
}

}  // namespace

auto SOUND::VIEWS::CHANGES::parsed(const String &run, Tempo &row) -> Flag {
  if (::fetched(run, row.tempo)) return true;
  unread(run, ::FORM);
  return false;
}

auto SOUND::VIEWS::CHANGES::worded(const Tempo &row) -> String {
  return std::format("{:g}", row.tempo);
}

void SOUND::VIEWS::CHANGES::dressed(
  GUI::Handle page, const String &id, const Tempo &row) {
  const Float resting = TRANSPORT::held().tempos.front().tempo;
  GUI::set(
    page, id.c_str(),
    GUI::Dial{
      TRANSPORT::SLOWEST, TRANSPORT::FASTEST, resting, ::SMOOTH,
      GUI::Dial::DIAL});
  GUI::set(page, id.c_str(), GUI::Value{row.tempo});
}

auto SOUND::VIEWS::CHANGES::taken(
  GUI::Handle page, const String &id, const Tempo &row) -> Flag {
  if (GUI::GET::dialled(page, id.c_str())) {
    if (GUI::GET::editing(page) == id) GUI::edit(page, "");
    ::turned(row.at, GUI::GET::value(page, id.c_str()));
    return true;
  }
  if (!GUI::GET::committed(page, id.c_str())) return false;
  Tempo typed = row;
  const String run = GUI::GET::text(page, id.c_str());
  if (parsed(run, typed) && run != worded(row))
    COMMANDS::paced(row.at, bounded(typed.tempo));
  GUI::edit(page, "");
  return true;
}

auto SOUND::VIEWS::CHANGES::paced(Whole from, Whole to) -> Flag {
  if (stands(TRANSPORT::held().tempos, to)) return refused(::KIND);
  const Float tempo = TRANSPORT::paced(from);
  HISTORY::begin();
  const Flag carried = COMMANDS::paced(to, tempo) && COMMANDS::paced(from);
  filed(std::format("{} {:g}", ::KIND, tempo), from, to);
  HISTORY::end();
  return carried;
}

void SOUND::VIEWS::CHANGES::settled() {
  if (!::dialling || GUI::GET::held(document())) return;
  HISTORY::end();
  ::dialling = false;
}
