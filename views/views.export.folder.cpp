// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <format>

#include "../commands.hpp"
#include "../session.hpp"
#include "../text.hpp"
#include "views.disk.hpp"
#include "views.export.hpp"
#include "views.files.hpp"
#include "views.kept.hpp"
#include "views.letters.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot KEY = "export";
constexpr STRING::Hot FIELD = "folder";
constexpr STRING::Hot FIRST = "/Music/Islands";
constexpr STRING::Hot HOMELESS = "exports";
constexpr STRING::Hot DOOR = "export.folder", NAMED = "export.foldered";
constexpr STRING::Hot SAID = "exports {} {}";

void foldered(SHELL::Session &session) {
  const Vector<String> &asked = session.arguments;
  if (asked.size() > 2) {
    if (!VIEWS::EXPORT::FORM::put(asked[1], asked[2]))
      return session.print("exports refused: no such choice");
    return session.print(std::format(::SAID, asked[1], asked[2]));
  }
  if (asked.size() > 1) VIEWS::EXPORT::keep(asked[1]);
  session.print(std::format("exports {}", VIEWS::EXPORT::folder()));
}

[[maybe_unused]] const Flag offered = COMMANDS::offer(
  {{"exports", "", ::foldered}});

}  // namespace

auto SOUND::VIEWS::EXPORT::kept(const String &field) -> String {
  FIELDS::Map row;
  String value;
  if (SESSION::settled(::KEY, row)) KEPT::text(row, field, value);
  return value;
}

void SOUND::VIEWS::EXPORT::keep(const String &field, const String &value) {
  FIELDS::Map row;
  SESSION::settled(::KEY, row);
  row[field] = value;
  SESSION::settle(::KEY, row);
}

auto SOUND::VIEWS::EXPORT::folder() -> String {
  if (const String held = kept(::FIELD); !held.empty()) return held;
  const std::filesystem::path home(DISK::home());
  return home.empty() ? String(::HOMELESS) : home.generic_string() + ::FIRST;
}

void SOUND::VIEWS::EXPORT::keep(const String &folder) { keep(::FIELD, folder); }

auto SOUND::VIEWS::EXPORT::foldered(GUI::Handle page) -> Flag {
  const String path = FILES::taken(::DOOR);
  if (!path.empty()) {
    keep(path);
    FILES::lower();
  }
  if (!FILES::stands() && GUI::GET::clicked(page, ::DOOR))
    FILES::folder(::DOOR, TEXT::get(::NAMED), folder());
  LETTERS::path(page, ::DOOR, folder());
  return !path.empty();
}
