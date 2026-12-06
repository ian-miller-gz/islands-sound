// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>
#include <format>

#include "../piano/piano.face.hpp"
#include "lane.internal.hpp"

namespace {
using namespace SOUND;
namespace LANE = SOUND::VIEWS::LANE;

constexpr STRING::Hot NAME = "scope";
constexpr STRING::Hot HELP = "scopes lane editor: scope [placement]";
constexpr STRING::Hot ANSWER = "scope {}";
constexpr STRING::Hot ABSENT = "none";
constexpr STRING::Hot REFUSED = "scope refused: no such placement";
constexpr STRING::Hot LINE = "lane scope {}";
constexpr STRING::Hot DRESSED = "dress {}";
constexpr Whole SAID = 2;

auto number(const String &text) -> Whole {
  Whole n = NONE;
  const char *end = text.data() + text.size();
  const auto [stop, fault] = std::from_chars(text.data(), end, n);
  return fault == std::errc{} && stop == end ? n : NONE;
}

auto spoken(Whole clip) -> String {
  return clip == NONE ? String(::ABSENT) : std::format("{}", clip);
}

void scope(SHELL::Session &session) {
  const Vector<String> &arguments = session.arguments;
  if (arguments.size() > ::SAID) return session.print(::REFUSED);
  const Whole clip = arguments.size() == ::SAID ? ::number(arguments[1]) : NONE;
  if (arguments.size() == ::SAID && clip == NONE)
    return session.print(::REFUSED);
  if (!LANE::scope(clip)) return session.print(::REFUSED);
  session.print(std::format(::ANSWER, ::spoken(clip)));
}

}  // namespace

auto SOUND::VIEWS::LANE::words() -> Vector<SHELL::Command> {
  Vector<SHELL::Command> said = {{::NAME, ::HELP, ::scope}};
  for (const SHELL::Command &one : ROLL::words()) said.push_back(one);
  return said;
}

void SOUND::VIEWS::LANE::scoped(SHELL::Session &session) {
  const Face *one = held();
  if (one == nullptr || (scoped(*one) == NONE && !visited(*one))) return;
  session.print(std::format(::LINE, ::spoken(scoped(*one))));
  if (GET::scoped() != nullptr) session.print(std::format(::DRESSED, DRESS));
}
