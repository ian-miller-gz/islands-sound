// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../commands.hpp"
#include "../session.hpp"
#include "views.export.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot KEY = "export";
constexpr STRING::Hot FIELD = "folder";
constexpr STRING::Hot FIRST = "/Music/Islands";
constexpr STRING::Hot HOMELESS = "exports";

void foldered(SHELL::Session &session) {
  if (session.arguments.size() > 1) VIEWS::EXPORT::keep(session.arguments[1]);
  session.print(std::format("exports {}", VIEWS::EXPORT::folder()));
}

[[maybe_unused]] const Flag offered = COMMANDS::offer(
  {{"exports", "", ::foldered}});

}  // namespace

auto SOUND::VIEWS::EXPORT::folder() -> String {
  FIELDS::Map row;
  if (SESSION::settled(::KEY, row))
    if (const auto *kept = std::get_if<String>(&row[::FIELD])) return *kept;
  const char *home = std::getenv("HOME");
  return home == nullptr ? String(::HOMELESS) : String(home) + ::FIRST;
}

void SOUND::VIEWS::EXPORT::keep(const String &folder) {
  SESSION::settle(::KEY, FIELDS::Map{{::FIELD, FIELDS::Value{folder}}});
}
