// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "views.choose.hpp"
#include "views.cycle.hpp"
#include "views.flags.marks.hpp"
#include "views.marks.hpp"

namespace {
using namespace SOUND;
namespace CHOOSE = SOUND::VIEWS::CHOOSE;
namespace MARKS = SOUND::VIEWS::MARKS;

constexpr STRING::Hot WHOSE = "marks";

Span bar;
Whole offered = 0;

template <CHOOSE::Kind kind>
void ask(const Span &at) {
  CHOOSE::raise(kind, at.from);
}

struct Row {
  STRING::Hot label;
  void (*act)(const Span &at);
};

constexpr Row ROWS[] = {
  {"menu.marks.tag-here", MARKS::tagged},
  {"menu.marks.loop-here", MARKS::looped},
  {"menu.marks.start-here", MARKS::opened},
  {"menu.marks.end-here", MARKS::closed},
  {"menu.marks.key-here", ::ask<CHOOSE::KEY>},
  {"menu.marks.tempo-here", ::ask<CHOOSE::TEMPO>},
  {"menu.marks.metre-here", ::ask<CHOOSE::METRE>}};

void took(Whole row) {
  if (row < ::offered) ::ROWS[row].act(::bar);
  ::bar = {};
}

auto marked(const String &strip, const GUI::NGA::Ask &ask) -> Whole {
  if (!ask.asked || !ask.board.empty()) return NONE;
  const String stem = strip + ".";
  if (ask.target.compare(0, stem.size(), stem) != 0) return NONE;
  const String tail = ask.target.substr(stem.size());
  const String word = tail.substr(0, tail.find('.'));
  return COMMANDS::counted(word);
}

auto worded(Whole rows, VIEWS::TOOLTIPS::Reading said) -> Vector<String> {
  Vector<String> labels;
  for (Whole row = 0; row < rows && row < std::size(::ROWS); ++row)
    labels.push_back(said(::ROWS[row].label));
  return labels;
}

}  // namespace

void SOUND::VIEWS::asked(
  const String &strip, const Vector<GUI::SAC::LADDER::Mark> &dressed,
  Whole span, Pulsed pulsed, Whole rows) {
  if (::bar.to > ::bar.from) {
    const Whole row = MENU::taken(::WHOSE);
    if (row != NONE) return ::took(row);
    if (!MENU::standing()) ::bar = {};
  }
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(document());
  const Whole mark = ::marked(strip, ask);
  if (mark == NONE || mark >= dressed.size()) return;
  const Integer at = dressed[mark].at;
  const Integer end = at + Integer(spanned(dressed, mark, span));
  if (end <= 0) return;
  ::bar = {pulsed(at < 0 ? 0 : Whole(at)), pulsed(Whole(end))};
  if (::bar.to <= ::bar.from) return void(::bar = {});
  ::offered = rows;
  MENU::raise(::worded(rows, TEXT::get), ask.x, ask.y, ::WHOSE);
  MENU::tips(::worded(rows, TOOLTIPS::filled));
}
