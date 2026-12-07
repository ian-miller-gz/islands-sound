// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.file.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;
namespace FILE = VIEWS::FILE;

constexpr STRING::Hot ROWS = "shelf.rows";
constexpr STRING::Hot DROP = "shelf.drop";
constexpr Whole LONGEST = 34;
constexpr STRING::Hot HEAD = "ask.drop.head";
constexpr STRING::Hot NOTE = "ask.drop.note";
constexpr STRING::Hot DOORS[] = {"ask.drop.delete", "ask.drop.cancel"};

String doomed;

void doom(const String &name) {
  ::doomed = name;
  VIEWS::ASK::raise(
    ::DROP, {TEXT::get(::HEAD),
             TEXT::fill(::NOTE, name),
             {TEXT::get(::DOORS[0]), TEXT::get(::DOORS[1])},
             true});
}

auto pressed(GUI::Handle page, const String &cell, const String &name) -> Flag {
  if (GUI::GET::clicked(page, (cell + ".edit").c_str()))
    return FILE::retitle(name), true;
  if (!GUI::GET::clicked(page, (cell + ".shed").c_str())) return false;
  return ::doom(name), true;
}

}  // namespace

void SOUND::VIEWS::FILE::rowed(const Vector<String> &names) {
  const GUI::Handle page = document();
  if (ASK::taken(::DROP) == 0) relisted(COMMANDS::erase(::doomed));
  const Whole first = GUI::GET::first(page, ::ROWS);
  for (Whole row = 0; first + row < names.size(); ++row) {
    const String cell = std::format("{}.{}", ::ROWS, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    const String &name = names[first + row];
    if (::pressed(page, cell, name)) return;
    GUI::set(
      page, (cell + ".name").c_str(), GUI::Text{fitted(name, ::LONGEST)});
    GUI::set(
      page, (cell + ".shed").c_str(),
      GUI::Visibility{name != SESSION::held().name});
  }
}
