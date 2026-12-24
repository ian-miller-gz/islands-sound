// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.files.folder.hpp"

#include <filesystem>

#include "views.files.hpp"
#include "views.files.rows.hpp"

namespace {
using namespace SOUND;
using Path = std::filesystem::path;

constexpr STRING::Hot FIELD = "files.path", LIST = "files.rows";

Flag up = false;

auto nearest(Path path) -> String {
  std::error_code error;
  while (!path.empty() && !std::filesystem::is_directory(path, error)) {
    if (path == path.parent_path()) return {};
    path = path.parent_path();
  }
  return path.string();
}

}  // namespace

void SOUND::VIEWS::FILES::folder(
  STRING::Hot whose, const String &name, const String &path) {
  raise(whose, name);
  FOLDER::raise(document(), path);
}

void SOUND::VIEWS::FILES::FOLDER::raise(GUI::Handle page, const String &path) {
  ::up = true;
  ROWS::bare(true);
  ROWS::enter(page, ::nearest(path));
  GUI::set(page, ::FIELD, GUI::Text{path});
}

void SOUND::VIEWS::FILES::FOLDER::lower() {
  ::up = false;
  ROWS::bare(false);
}

auto SOUND::VIEWS::FILES::FOLDER::stands() -> Flag { return ::up; }

auto SOUND::VIEWS::FILES::FOLDER::take(GUI::Handle page) -> String {
  const Whole row = GUI::GET::cursor(page, ::LIST);
  if (const String folder = ROWS::folder(row); !folder.empty()) return folder;
  return GUI::GET::text(page, ::FIELD);
}
