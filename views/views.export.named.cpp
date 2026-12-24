// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../session.hpp"
#include "../timeline.hpp"
#include "views.export.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot UNNAMED = "track";
constexpr STRING::Hot FORBIDDEN = "<>:\"/\\|?*";
constexpr STRING::Hot TRAILING = " .";
constexpr char STAND = '_';
constexpr STRING::Hot SESSIONED = "{} - {}";
constexpr STRING::Hot TWIN = "{} ({})";

auto forbidden(char letter) -> Flag {
  return static_cast<unsigned char>(letter) < ' ' ||
         String(::FORBIDDEN).find(letter) != String::npos;
}

}  // namespace

auto SOUND::VIEWS::EXPORT::plain(String name) -> String {
  std::ranges::replace_if(name, ::forbidden, ::STAND);
  const Whole last = name.find_last_not_of(::TRAILING);
  name.resize(last == String::npos ? 0 : last + 1);
  return name.empty() ? String(::UNNAMED) : name;
}

auto SOUND::VIEWS::EXPORT::named(
  const Vector<String> &taken, const String &track) -> String {
  const String &session = SESSION::held().name;
  const String base =
    plain(session.empty() ? track : std::format(::SESSIONED, session, track));
  String name = base;
  for (Whole twin = 2; std::ranges::contains(taken, name); ++twin)
    name = std::format(::TWIN, base, twin);
  return name;
}
