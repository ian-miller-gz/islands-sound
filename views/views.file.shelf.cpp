// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.file.hpp"
#include "views.hpp"

namespace {
using namespace SOUND;
namespace FILE = VIEWS::FILE;

constexpr STRING::Hot ASK = "shelf.ask";
constexpr STRING::Hot ROWS = "shelf.rows";
constexpr STRING::Hot NOTE = "shelf.note";
constexpr STRING::Hot TAKE = "shelf.take";
constexpr STRING::Hot CANCEL = "shelf.cancel";
constexpr STRING::Hot EMPTY = "shelf.note.empty";
constexpr Float HEAD = 32.0f, FOOT = 100.0f;
constexpr Whole SHOWN = 10;

Flag up = false;
Vector<String> names;

void listed() { ::names = SESSION::names(); }

void marked(GUI::Handle page) {
  const auto row = std::ranges::find(::names, SESSION::latest());
  GUI::set(page, ::ROWS, GUI::Rows{::names.size()});
  GUI::set(
    page, ::ROWS,
    GUI::Cursor{
      row == ::names.end() ? GUI::Cursor::NONE : Whole(row - ::names.begin())});
}

void sized(GUI::Handle page) {
  const Float step =
    GUI::GET::pitch(page, ::ROWS) + GUI::GET::pad(page, ::ROWS);
  const Whole rows = std::clamp<Whole>(::names.size(), 1, ::SHOWN);
  const GUI::Extent size = GUI::GET::extent(page, ::ASK);
  GUI::set(
    page, ::ASK, GUI::Extent{size.w, ::HEAD + Float(rows) * step + ::FOOT});
  GUI::set(page, ::ROWS, GUI::Rows{::names.size()});
  if (::names.empty()) GUI::set(page, ::NOTE, GUI::Text{TEXT::get(::EMPTY)});
}

void chosen(GUI::Handle page) {
  const Flag took = GUI::GET::activated(page, ::ROWS);
  if (!took && !GUI::GET::clicked(page, ::TAKE)) return;
  const Whole row = GUI::GET::cursor(page, ::ROWS);
  if (row >= ::names.size()) return;
  ::up = false;
  FILE::ask(FILE::OPEN, ::names[row]);
}

}  // namespace

auto SOUND::VIEWS::FILE::shelved() -> Flag { return ::up; }

auto SOUND::VIEWS::FILE::listed() -> Whole { return ::names.size(); }

void SOUND::VIEWS::FILE::shelve() {
  ::up = true;
  ::listed();
  retitle(String());
  GUI::set(document(), ::NOTE, GUI::Text{String()});
  ::marked(document());
}

void SOUND::VIEWS::FILE::relisted(const String &note) {
  ::listed();
  GUI::set(document(), ::NOTE, GUI::Text{note});
}

void SOUND::VIEWS::FILE::shelf() {
  const GUI::Handle page = document();
  GUI::set(page, ::ASK, GUI::Visibility{::up});
  if (!::up) return;
  ::sized(page);
  rowed(::names);
  const Flag typing = retitled();
  if (ASK::busy()) return;
  if (!typing) ::chosen(page);
  if (!GUI::GET::clicked(page, ::CANCEL) && !VIEWS::escaped()) return;
  ::up = false;
  retitle(String());
}
