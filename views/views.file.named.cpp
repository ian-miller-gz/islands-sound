// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../text.hpp"
#include "views.file.hpp"
#include "views.letters.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LABEL = "session.name";
constexpr STRING::Hot UNNAMED = "session.unnamed";
constexpr STRING::Hot UNSAVED = "• ";
constexpr STRING::Hot MORE = "…";

}  // namespace

auto SOUND::VIEWS::FILE::fitted(const String &name, Whole longest) -> String {
  Whole letters = 0, at = 0;
  for (; at < name.size() && letters < longest; ++letters)
    for (++at; at < name.size() && (name[at] & 0xc0) == 0x80;) ++at;
  return at < name.size() ? name.substr(0, at) + ::MORE : name;
}

auto SOUND::VIEWS::FILE::trimmed(const String &name) -> String {
  const Whole from = name.find_first_not_of(' ');
  if (from == String::npos) return {};
  return name.substr(from, name.find_last_not_of(' ') - from + 1);
}

void SOUND::VIEWS::FILE::named() {
  const String &held = SESSION::held().name;
  const String name = held.empty() ? TEXT::get(::UNNAMED) : held;
  LETTERS::fit(
    document(), ::LABEL,
    (COMMANDS::dirty() ? String(::UNSAVED) : String()) + name);
}
