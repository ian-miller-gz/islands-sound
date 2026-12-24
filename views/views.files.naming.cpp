// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.files.naming.hpp"

#include <filesystem>

#include "../text.hpp"
#include "views.files.hpp"
#include "views.files.rows.hpp"

namespace {
using namespace SOUND;
using Path = std::filesystem::path;

constexpr STRING::Hot FIELD = "files.path", NOTE = "files.note";
constexpr STRING::Hot HEAD = "files.ask.head", NAMED = "files.head.named";
constexpr STRING::Hot TAKE = "files.take", SAVE = "files.save";
constexpr STRING::Hot UNNAMED = "files.note.unnamed";

Flag up = false;
String leaf, folder, act;
Path before;

auto typed(GUI::Handle page) -> Path { return GUI::GET::text(page, ::FIELD); }

auto named() -> Flag {
  return ::before.has_filename() && ::before.parent_path() == Path(::folder);
}

void written(GUI::Handle page) {
  const String path = (Path(::folder) / ::leaf).string();
  const Whole from = path.size() - ::leaf.size();
  const Whole to = path.size() - Path(::leaf).extension().string().size();
  GUI::set(page, ::FIELD, GUI::Text{path});
  GUI::edit(page, ::FIELD);
  GUI::set(page, ::FIELD, GUI::Caret{to, from});
}

}  // namespace

void SOUND::VIEWS::FILES::write(
  STRING::Hot whose, const String &name, const String &path) {
  raise(whose, name);
  ::act = name;
  GUI::set(document(), ::TAKE, GUI::Text{TEXT::get(::SAVE)});
  NAMING::raise(document(), path);
}

void SOUND::VIEWS::FILES::NAMING::raise(GUI::Handle page, const String &path) {
  ::up = true;
  ::leaf = Path(path).filename().string();
  ::folder = Path(path).parent_path().string();
  ROWS::enter(page, ::folder);
  ::written(page);
  ::before = ::typed(page);
  frame(page);
}

void SOUND::VIEWS::FILES::NAMING::lower() { ::up = false; }

auto SOUND::VIEWS::FILES::NAMING::stands() -> Flag { return ::up; }

void SOUND::VIEWS::FILES::NAMING::pick(GUI::Handle page) {
  const String file = ROWS::take(page);
  if (file.empty()) return;
  ::leaf = Path(file).filename().string();
  ::written(page);
}

auto SOUND::VIEWS::FILES::NAMING::take(GUI::Handle page) -> String {
  const Path path = ::typed(page);
  std::error_code error;
  if (path.has_filename() && !std::filesystem::is_directory(path, error))
    return path.string();
  GUI::set(page, ::NOTE, GUI::Text{TEXT::get(::UNNAMED)});
  return {};
}

void SOUND::VIEWS::FILES::NAMING::frame(GUI::Handle page) {
  if (!::up) return;
  if (ROWS::shown() != ::folder) {
    if (::named() && ::before.string() != ROWS::shown())
      ::leaf = ::before.filename().string();
    ::folder = ROWS::shown();
    ::written(page);
  }
  ::before = ::typed(page);
  const String name = ::before.filename().string();
  GUI::set(page, ::HEAD, GUI::Text{TEXT::fill(::NAMED, ::act, name)});
}
