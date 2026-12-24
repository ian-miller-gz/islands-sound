// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <utility>

#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.export.hpp"
#include "views.file.hpp"
#include "views.files.hpp"
#include "views.refusals.hpp"

namespace {
using namespace SOUND;
namespace FILE = VIEWS::FILE;
namespace FILES = VIEWS::FILES;

constexpr STRING::Hot FOUND = "menu.file.found", LEAVE = "menu.file.export";
constexpr STRING::Hot REPLACE = "file.song.replace";
constexpr STRING::Hot HEAD = "ask.export.replace.head";
constexpr STRING::Hot NOTE = "ask.export.replace.note";
constexpr STRING::Hot REPLACES = "ask.export.replace.replace",
                      CANCELS = "ask.export.replace.cancel";
constexpr STRING::Hot SUFFIX = ".mid", UNNAMED = "song";
constexpr Whole ONE = 1;

String waiting;

void written(const String &path) {
  const COMMANDS::Answer told = COMMANDS::SONG::exported(path);
  if (!told.done) return FILES::refused(VIEWS::REFUSALS::said(told.notice));
  VIEWS::EXPORT::keep(std::filesystem::path(path).parent_path().string());
  VIEWS::TOLD::say(told.notice);
  FILES::lower();
}

void founded(const String &path) {
  const STRING::Hot why = COMMANDS::SONG::refusal(path);
  if (why[0] != '\0') return FILES::refused(VIEWS::REFUSALS::said(why));
  FILES::lower();
  FILE::ask(FILE::FOUND, path);
}

void left(const String &path) {
  const String whole = COMMANDS::SONG::named(path) ? path : path + ::SUFFIX;
  std::error_code error;
  if (!std::filesystem::exists(whole, error)) return ::written(whole);
  ::waiting = whole;
  VIEWS::ASK::raise(
    ::REPLACE, {TEXT::get(::HEAD),
                TEXT::fill(::NOTE, ::ONE),
                {::REPLACES, ::CANCELS},
                true});
}

}  // namespace

void SOUND::VIEWS::FILE::SONG::found() {
  FILES::raise(::FOUND, TEXT::get(::FOUND));
}

void SOUND::VIEWS::FILE::SONG::leave() {
  const String &name = SESSION::held().name;
  const std::filesystem::path folder = EXPORT::folder();
  std::error_code error;
  std::filesystem::create_directories(folder, error);
  const String leaf = (name.empty() ? String(::UNNAMED) : name) + ::SUFFIX;
  FILES::write(::LEAVE, TEXT::get(::LEAVE), (folder / leaf).string());
}

void SOUND::VIEWS::FILE::SONG::frame() {
  if (ASK::taken(::REPLACE) == 0) ::written(std::exchange(::waiting, {}));
  if (const String path = FILES::taken(::FOUND); !path.empty()) ::founded(path);
  if (const String path = FILES::taken(::LEAVE); !path.empty()) ::left(path);
}
