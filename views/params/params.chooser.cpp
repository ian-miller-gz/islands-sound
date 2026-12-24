// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "params.group.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::RACK;

Vector<String> run;
Row whose;
String claim;
Flag drawn = false;

void lower(GUI::Handle page) {
  GUI::set(page, PLATE, GUI::Visibility{false});
  ::run.clear();
  ::claim.clear();
  ::drawn = false;
}

void given(Whole row) {
  if (head(::whose)) return grouped(::whose, row);
  moved(::whose, VIEWS::RIG::valued(described(::whose), row));
}

void took(GUI::Handle page) {
  const Whole row = GUI::GET::cursor(page, WORDS);
  if (row < ::run.size()) ::given(row);
  ::lower(page);
}

auto elsewhere(GUI::Handle page) -> Flag {
  if (VIEWS::escaped()) return true;
  for (const GUI::Event &event : GUI::GET::events(page))
    if (
      event.kind == GUI::Event::PRESSED && String(event.id) != ::claim &&
      !String(event.id).starts_with(PLATE))
      return true;
  return false;
}

}  // namespace

auto SOUND::VIEWS::RACK::choosing() -> Flag {
  return GUI::GET::visibility(VIEWS::document(), PLATE);
}

void SOUND::VIEWS::RACK::raise(
  GUI::Handle page, const String &cell, const Row &row) {
  const Standing standing = read(row);
  const AUDIO::PLUGIN::Control &published = standing.published;
  const Whole step = RIG::stepped(published, standing.value);
  offer(page, cell, row, published.labels, step);
}

void SOUND::VIEWS::RACK::offer(
  GUI::Handle page, const String &cell, const Row &row,
  const Vector<String> &run, Whole cursor) {
  if (choosing() && ::claim == cell) return ::lower(page);
  ::run = run;
  ::whose = row;
  plate(page, ::run);
  GUI::set(page, WORDS, GUI::Cursor{cursor});
  GUI::set(page, PLATE, GUI::Visibility{true});
  seated(page, cell, row);
}

void SOUND::VIEWS::RACK::seated(
  GUI::Handle page, const String &cell, const Row &row) {
  if (!choosing() || !CONTROL::same(row, ::whose)) return;
  ::claim = cell;
  ::drawn = true;
  GUI::set(page, PLATE, hung(page, cell));
}

void SOUND::VIEWS::RACK::chooser() {
  const GUI::Handle page = VIEWS::document();
  if (!choosing()) return;
  if (!std::exchange(::drawn, false)) return ::lower(page);
  plate(page, ::run);
  if (GUI::GET::activated(page, WORDS)) return ::took(page);
  if (::elsewhere(page)) ::lower(page);
}

void SOUND::VIEWS::RACK::shed() {
  if (choosing()) ::lower(VIEWS::document());
}

void SOUND::VIEWS::RACK::chooser(SHELL::Session &session) {
  if (!choosing()) return;
  session.print(std::format(
    "chooser {} {} rows {} cursor {}", ::whose.node, ::whose.parameter,
    ::run.size(), GUI::GET::cursor(VIEWS::document(), WORDS)));
  for (Whole step = 0; step < ::run.size(); ++step)
    session.print(std::format("step {} {}", step, ::run[step]));
}
