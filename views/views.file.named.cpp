// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "views.file.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LABEL = "session.name";
constexpr STRING::Hot UNNAMED = "unnamed";
constexpr STRING::Hot UNSAVED = "• ";
constexpr STRING::Hot MORE = "…";
constexpr Whole LONGEST = 11;

}  // namespace

auto SOUND::VIEWS::FILE::fitted(const String &name, Whole longest) -> String {
  Whole letters = 0, at = 0;
  for (; at < name.size() && letters < longest; ++letters)
    for (++at; at < name.size() && (name[at] & 0xc0) == 0x80;) ++at;
  return at < name.size() ? name.substr(0, at) + ::MORE : name;
}

void SOUND::VIEWS::FILE::named() {
  const String &held = SESSION::held().name;
  const String name =
    fitted(held.empty() ? String(::UNNAMED) : held, ::LONGEST);
  GUI::set(
    document(), ::LABEL,
    GUI::Text{(COMMANDS::dirty() ? String(::UNSAVED) : String()) + name});
}
