// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../commands.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "views.choose.hpp"
#include "views.cycle.hpp"
#include "views.flags.marks.hpp"
#include "views.told.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot TAGGED = "told.marks.tagged";
constexpr STRING::Hot LOOPED = "told.marks.looped";

auto last() -> Whole {
  const Whole frames = TIMELINE::ended(), at = VIEWS::pulsed(frames);
  return VIEWS::framed(at) < frames ? at + 1 : at;
}

}  // namespace

void SOUND::VIEWS::MARKS::tagged(const Span &at) {
  for (const Tag &tag : TRANSPORT::held().tags)
    if (tag.at == at.from) return VIEWS::TOLD::say(TEXT::get(::TAGGED));
  CHOOSE::raise(CHOOSE::MARKER, at.from);
}

void SOUND::VIEWS::MARKS::looped(const Span &at) {
  for (const Span &loop : TRANSPORT::held().loops)
    if (loop.from == at.from) return VIEWS::TOLD::say(TEXT::get(::LOOPED));
  COMMANDS::looped(at.from, at.to, String());
}

void SOUND::VIEWS::MARKS::opened(const Span &at) {
  const Whole to = std::max(TRANSPORT::held().ends.to, at.from);
  const Whole ends = to > at.from ? to : ::last();
  COMMANDS::ended(at.from, ends > at.from ? ends : at.to);
}

void SOUND::VIEWS::MARKS::closed(const Span &at) {
  const Span ends = TRANSPORT::held().ends;
  COMMANDS::ended(ends.from < at.to ? ends.from : at.from, at.to);
}
