// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "developer.internal.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;

constexpr STRING::Hot LINE =
  "developer {} pick {} keys {} chosen {} changes {}";
constexpr STRING::Hot ON = "on", OFF = "off", BLANK = "-";
constexpr STRING::Hot CHANGE = "change {} {} {} {} from {} to {}";

auto worded(const String &text) -> String {
  return text.empty() ? BLANK : text;
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::state(SHELL::Session &session) {
  const auto flag = [](Flag on) { return on ? ::ON : ::OFF; };
  const Vector<PROPOSALS::Change> &held = PROPOSALS::held();
  session.print(
    std::format(
      ::LINE, flag(standing()), flag(PICK::standing()), flag(handed()),
      ::worded(chosen().id), standing() ? held.size() : 0));
  if (!standing()) return;
  for (const PROPOSALS::Change &change : held)
    session.print(
      std::format(
        ::CHANGE, change.what, ::worded(change.dress), change.id,
        ::worded(change.key), change.before, change.after));
}
