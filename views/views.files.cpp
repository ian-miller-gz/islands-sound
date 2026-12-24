// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.files.hpp"

#include <filesystem>
#include <utility>

#include "../text.hpp"
#include "views.ask.hpp"
#include "views.files.folder.hpp"
#include "views.files.naming.hpp"
#include "views.files.rows.hpp"
#include "views.settings.hpp"

namespace {
using namespace SOUND;
namespace FILES = VIEWS::FILES;

constexpr STRING::Hot ASK = "files.ask";
constexpr STRING::Hot HEAD = "files.ask.head";
constexpr STRING::Hot PATH = "files.path";
constexpr STRING::Hot LIST = "files.rows";
constexpr STRING::Hot NOTE = "files.note";
constexpr STRING::Hot TAKE = "files.take";
constexpr STRING::Hot CANCEL = "files.cancel";
constexpr STRING::Hot UNREAD = "files.note.unread";
constexpr STRING::Hot NONE_CHOSEN = "files.note.none";
constexpr STRING::Hot KEPT = "audio folder";

STRING::Hot claim = "";
String file;
Flag up = false;

void noted(GUI::Handle page, const String &note) {
  GUI::set(page, ::NOTE, GUI::Text{note});
}

void typed(GUI::Handle page) {
  const String path = GUI::GET::text(page, ::PATH);
  std::error_code error;
  const Flag stands = std::filesystem::is_directory(path, error);
  if (FILES::FOLDER::stands() && !stands)
    ::file = path;
  else if (FILES::NAMING::stands() && !stands)
    ::file = FILES::NAMING::take(page);
  else if (std::filesystem::is_regular_file(path, error))
    ::file = path;
  else if (!FILES::ROWS::enter(page, path))
    ::noted(page, TEXT::get(::UNREAD));
}

void chosen(GUI::Handle page) {
  if (FILES::NAMING::stands()) return void(::file = FILES::NAMING::take(page));
  if (FILES::FOLDER::stands()) return void(::file = FILES::FOLDER::take(page));
  if (GUI::GET::cursor(page, ::LIST) == GUI::Cursor::NONE)
    return ::noted(page, TEXT::get(::NONE_CHOSEN));
  ::file = FILES::ROWS::take(page);
}

}  // namespace

void SOUND::VIEWS::FILES::raise(STRING::Hot whose, const String &name) {
  const GUI::Handle page = document();
  ::claim = whose;
  ::file.clear();
  ::up = true;
  GUI::set(page, ::HEAD, GUI::Text{name});
  ::noted(page, String());
  GUI::set(page, ::TAKE, GUI::Text{TEXT::get(::TAKE)});
  NAMING::lower();
  FOLDER::lower();
  if (!ROWS::enter(page, VIEWS::KEPT::get(::KEPT)))
    ROWS::enter(page, DISK::music());
}

auto SOUND::VIEWS::FILES::taken(STRING::Hot whose) -> String {
  if (::file.empty() || String(whose) != ::claim) return {};
  if (!FOLDER::stands())
    VIEWS::KEPT::put(
      ::KEPT, std::filesystem::path(::file).parent_path().string());
  return std::exchange(::file, {});
}

void SOUND::VIEWS::FILES::refused(const String &why) {
  ::noted(document(), why);
}

void SOUND::VIEWS::FILES::lower() { ::up = false; }

auto SOUND::VIEWS::FILES::stands() -> Flag { return ::up; }

void SOUND::VIEWS::FILES::frame() {
  const GUI::Handle page = document();
  GUI::set(page, ::ASK, GUI::Visibility{::up});
  if (!::up || ASK::busy()) return;
  if (GUI::GET::selected(page, ::LIST)) ::noted(page, String());
  if (GUI::GET::committed(page, ::PATH)) ::typed(page);
  const Flag picked = GUI::GET::activated(page, ::LIST);
  if (picked && NAMING::stands())
    NAMING::pick(page);
  else if (picked && FOLDER::stands())
    ROWS::take(page);
  else if (picked || GUI::GET::clicked(page, ::TAKE))
    ::chosen(page);
  ROWS::frame(page);
  NAMING::frame(page);
  if (GUI::GET::clicked(page, ::CANCEL) || VIEWS::escaped()) lower();
}
