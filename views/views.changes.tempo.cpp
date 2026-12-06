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
constexpr STRING::Hot FORM = "beats a minute, as 120";

Flag dialling = false;

auto read(const String &run, Float &value) -> Flag {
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
  Float tempo = row.tempo;
  const String run = GUI::GET::text(page, id.c_str());
  if (::read(run, tempo))
    COMMANDS::paced(row.at, bounded(tempo));
  else
    unread(::KIND, run, ::FORM);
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
