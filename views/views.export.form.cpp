// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../commands.hpp"
#include "../text.hpp"
#include "views.export.hpp"
#include "views.menu.marked.hpp"

namespace {
using namespace SOUND;
namespace EXPORTS = COMMANDS::EXPORTS;
using EXPORTS::Form;

constexpr Whole MOST = 4;

struct Answer {
  STRING::Hot said = "", key = "";
  Whole value = 0;
  auto stands() const -> Flag { return *key != '\0'; }
};

struct Option {
  STRING::Hot name = "", door = "";
  Whole Form::*into = nullptr;
  Answer answers[MOST];
};

constexpr Option OPTIONS[] = {
  {"range",
   "export.range",
   &Form::range,
   {{"song", "export.range.song", EXPORTS::SONG},
    {"loop", "export.range.loop", EXPORTS::LOOP},
    {"clips", "export.range.clips", EXPORTS::CLIPS}}},
  {"depth",
   "export.depth",
   &Form::depth,
   {{"16", "export.depth.16", EXPORTS::SIXTEEN},
    {"24", "export.depth.24", EXPORTS::DEEP},
    {"32", "export.depth.32", EXPORTS::EXACT}}},
  {"rate",
   "export.rate",
   &Form::rate,
   {{"48000", "export.rate.48000", RATE},
    {"44100", "export.rate.44100", 44100},
    {"88200", "export.rate.88200", 88200},
    {"96000", "export.rate.96000", 96000}}},
  {"tail",
   "export.tail",
   &Form::tail,
   {{"automatic", "export.tail.automatic", EXPORTS::AUTOMATIC},
    {"silence", "export.tail.silence", EXPORTS::RINGING},
    {"none", "export.tail.none", EXPORTS::CUT}}}};

VIEWS::EXPORT::Chosen clips = nullptr;
Flag whole = false;

auto held(const Option &option) -> const Answer & {
  const String kept = VIEWS::EXPORT::kept(option.name);
  for (const Answer &answer : option.answers)
    if (answer.stands() && kept == answer.said) return answer;
  return option.answers[0];
}

auto keys(const Option &option) -> Vector<STRING::Hot> {
  Vector<STRING::Hot> keys;
  for (const Answer &answer : option.answers)
    if (answer.stands()) keys.push_back(answer.key);
  return keys;
}

auto standing(const Option &option) -> const Answer & {
  const Flag song = ::whole && option.into == &Form::range;
  return song ? option.answers[0] : ::held(option);
}

void raised(const Option &option) {
  const Vector<STRING::Hot> rows = ::keys(option);
  Vector<Flag> ticks;
  Vector<String> names, lines;
  for (const STRING::Hot key : rows) {
    names.push_back(TEXT::get(key));
    lines.push_back(VIEWS::TOOLTIPS::filled(key));
    ticks.push_back(::standing(option).key == key);
  }
  VIEWS::MENU::raise(names, option.door, option.door, ticks);
  VIEWS::MENU::tips(lines);
}

auto turned(GUI::Handle page, const Option &option) -> Flag {
  const Whole row = VIEWS::MENU::taken(option.door);
  const Flag took = row < ::keys(option).size();
  if (took) {
    VIEWS::EXPORT::keep(option.name, option.answers[row].said);
    if (option.into == &Form::range) ::whole = false;
  }
  if (GUI::GET::clicked(page, option.door)) ::raised(option);
  GUI::set(page, option.door, GUI::Text{TEXT::get(::standing(option).key)});
  return took;
}

}  // namespace

void SOUND::VIEWS::EXPORT::offer(Chosen chosen) { ::clips = chosen; }

auto SOUND::VIEWS::EXPORT::FORM::put(const String &name, const String &value)
  -> Flag {
  for (const Option &option : ::OPTIONS)
    for (const Answer &answer : option.answers)
      if (answer.stands() && name == option.name && value == answer.said) {
        keep(name, value);
        return true;
      }
  return false;
}

auto SOUND::VIEWS::EXPORT::FORM::get() -> COMMANDS::EXPORTS::Form {
  Form form;
  for (const Option &option : ::OPTIONS)
    form.*option.into = ::standing(option).value;
  if (form.range == EXPORTS::CLIPS && ::clips != nullptr)
    form.clips = ::clips();
  return form;
}

void SOUND::VIEWS::EXPORT::FORM::opened() {
  ::whole = false;
  const Span span = EXPORTS::spanned(get());
  ::whole = span.to <= span.from;
}

auto SOUND::VIEWS::EXPORT::FORM::turned(GUI::Handle page) -> Flag {
  Flag took = false;
  for (const Option &option : ::OPTIONS) took |= ::turned(page, option);
  return took;
}
