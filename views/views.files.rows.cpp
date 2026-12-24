// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.files.rows.hpp"

#include <filesystem>
#include <format>

#include "views.letters.hpp"

namespace {
using namespace SOUND;
using Path = std::filesystem::path;

constexpr STRING::Hot LIST = "files.rows";
constexpr STRING::Hot PATH = "files.path";
constexpr STRING::Hot UP = "files.up";
constexpr STRING::Hot INTO = "▸ {}";

String standing;
VIEWS::DISK::Folder held;
Flag bared = false;

auto count() -> Whole { return ::held.folders.size() + ::held.waves.size(); }

auto named(Whole row) -> String {
  const Whole folders = ::held.folders.size();
  if (row < folders) return std::format(::INTO, ::held.folders[row]);
  return ::held.waves[row - folders];
}

auto above(const String &folder) -> String {
  const Path path = Path(folder).lexically_normal();
  return (path.has_filename() ? path : path.parent_path())
    .parent_path()
    .string();
}

}  // namespace

auto SOUND::VIEWS::FILES::ROWS::enter(GUI::Handle page, const String &folder)
  -> Flag {
  const DISK::Folder read = DISK::read(folder);
  if (!read.readable) return false;
  ::held = read;
  if (::bared) ::held.waves.clear();
  ::standing = folder;
  GUI::set(page, ::PATH, GUI::Text{folder});
  GUI::set(page, ::LIST, GUI::Rows{::count()});
  GUI::set(page, ::LIST, GUI::Cursor{GUI::Cursor::NONE});
  return true;
}

void SOUND::VIEWS::FILES::ROWS::bare(Flag on) { ::bared = on; }

auto SOUND::VIEWS::FILES::ROWS::folder(Whole row) -> String {
  if (row >= ::held.folders.size()) return {};
  return (Path(::standing) / ::held.folders[row]).string();
}

auto SOUND::VIEWS::FILES::ROWS::shown() -> const String & { return ::standing; }

void SOUND::VIEWS::FILES::ROWS::up(GUI::Handle page) {
  enter(page, ::above(::standing));
}

void SOUND::VIEWS::FILES::ROWS::frame(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::UP)) up(page);
  GUI::set(page, ::UP, GUI::Visibility{::above(::standing) != ::standing});
  const Whole first = GUI::GET::first(page, ::LIST);
  for (Whole row = 0; first + row < ::count(); ++row) {
    const String cell = std::format("{}.{}", ::LIST, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    LETTERS::fit(page, cell.c_str(), ::named(first + row));
  }
}

auto SOUND::VIEWS::FILES::ROWS::take(GUI::Handle page) -> String {
  const Whole row = GUI::GET::cursor(page, ::LIST);
  if (row >= ::count()) return {};
  const Whole folders = ::held.folders.size();
  const Path folder(::standing);
  if (row >= folders) return (folder / ::held.waves[row - folders]).string();
  enter(page, (folder / ::held.folders[row]).string());
  return {};
}
