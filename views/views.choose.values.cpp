// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "views.changes.hpp"
#include "views.choose.internal.hpp"

namespace {
using namespace SOUND;
namespace CHOOSE = SOUND::VIEWS::CHOOSE;
namespace CHANGES = SOUND::VIEWS::CHANGES;

struct Value {
  CHOOSE::Kind kind = CHOOSE::TEMPO;
  STRING::Hot head = "";
  auto (*worded)(Whole at) -> String = nullptr;
  auto (*entered)(Whole at, const String &run) -> Flag = nullptr;
};

auto marker(Whole at) -> String {
  for (const Tag &tag : TRANSPORT::held().tags)
    if (tag.at == at) return tag.text;
  return {};
}

auto loop(Whole at) -> Span {
  for (const Span &span : TRANSPORT::held().loops)
    if (span.from == at) return span;
  return {};
}

auto paced(Whole at) -> String {
  return CHANGES::worded(Tempo{at, TRANSPORT::paced(at)});
}

auto pace(Whole at, const String &run) -> Flag {
  Tempo row{at};
  if (!CHANGES::parsed(run, row)) return false;
  if (CHANGES::stands(TRANSPORT::held().tempos, at) && run == ::paced(at))
    return true;
  COMMANDS::paced(at, CHANGES::bounded(row.tempo));
  return true;
}

auto metred(Whole at) -> String {
  return CHANGES::worded(TRANSPORT::metred(at));
}

auto metre(Whole at, const String &run) -> Flag {
  Metre row{at};
  if (!CHANGES::parsed(run, row)) return false;
  if (CHANGES::stands(TRANSPORT::held().metres, at) && run == ::metred(at))
    return true;
  COMMANDS::metred(at, row.numerator, row.denominator);
  return true;
}

auto marked(Whole at, const String &run) -> Flag {
  const Flag stood = CHANGES::stands(TRANSPORT::held().tags, at);
  if (!stood || run != ::marker(at)) COMMANDS::flagged(at, run);
  return true;
}

auto looped(Whole at) -> String { return ::loop(at).text; }

auto called(Whole at, const String &run) -> Flag {
  const Span held = ::loop(at);
  if (held.to > held.from && run != held.text)
    COMMANDS::looped(held.from, held.to, run);
  return true;
}

constexpr Value VALUES[] = {
  {CHOOSE::METRE, "choose.metre", ::metred, ::metre},
  {CHOOSE::TEMPO, "choose.tempo", ::paced, ::pace},
  {CHOOSE::MARKER, "choose.marker", ::marker, ::marked},
  {CHOOSE::LOOP, "choose.loop", ::looped, ::called}};

auto value(CHOOSE::Kind kind) -> const Value & {
  for (const Value &one : ::VALUES)
    if (one.kind == kind) return one;
  return ::VALUES[0];
}

}  // namespace

auto SOUND::VIEWS::CHOOSE::VALUES::head(Kind kind) -> String {
  return TEXT::get(::value(kind).head);
}

auto SOUND::VIEWS::CHOOSE::VALUES::worded(const Choice &choice) -> String {
  return ::value(choice.kind).worded(choice.at);
}

auto SOUND::VIEWS::CHOOSE::VALUES::entered(
  const Choice &choice, const String &run) -> Flag {
  return ::value(choice.kind).entered(choice.at, run);
}
