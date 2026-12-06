// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../commands.hpp"
#include "views.file.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;
namespace FILE = VIEWS::FILE;

constexpr STRING::Hot CROP = "shelf.name.crop";
constexpr STRING::Hot NAME = "shelf.name";
constexpr STRING::Hot DOOR = "shelf.rename";

String renaming;
Flag fresh = false;

void opened(GUI::Handle page) {
  GUI::set(page, ::NAME, GUI::Text{::renaming});
  GUI::edit(page, ::NAME);
  GUI::set(page, ::NAME, GUI::Caret{::renaming.size(), 0});
}

void kept(GUI::Handle page) {
  const String said = COMMANDS::rename(::renaming, GUI::GET::text(page, ::NAME));
  FILE::relisted(said);
  if (FILE::refused(said)) return void(GUI::edit(page, ::NAME));
  FILE::retitle(String());
}

}  // namespace

void SOUND::VIEWS::FILE::retitle(const String &name) {
  const GUI::Handle page = document();
  if (name.empty() && String(GUI::GET::editing(page)) == ::NAME) GUI::edit(page, "");
  ::renaming = name;
  ::fresh = !name.empty();
}

auto SOUND::VIEWS::FILE::retitled() -> Flag {
  const GUI::Handle page = document();
  const Flag up = !::renaming.empty();
  GUI::set(page, ::CROP, GUI::Visibility{up});
  GUI::set(page, ::DOOR, GUI::Visibility{up});
  if (!up) return false;
  if (std::exchange(::fresh, false)) ::opened(page);
  if (GUI::GET::committed(page, ::NAME) || GUI::GET::clicked(page, ::DOOR))
    ::kept(page);
  else if (VIEWS::escaped())
    retitle(String());
  return true;
}
