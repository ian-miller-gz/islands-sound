// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../text.hpp"
#include "../views.internal.hpp"
#include "developer.node.hpp"
#include "developer.panel.hpp"
#include "developer.shade.hpp"
#include "developer.sheet.hpp"
#include "developer.style.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace SHEET = DEVELOPER::SHEET;
namespace PANEL = DEVELOPER::PANEL;
using DEVELOPER::Stated;

constexpr STRING::Hot NAME = "developer.style", SHARED = "developer.shared";
constexpr STRING::Hot BODY = "developer.control";
constexpr Whole ROWS = 10;
constexpr Char JOIN = '=';

struct Count {
  DEVELOPER::Control of;
  String style;
  Whole others = 0;
};

Count count;

auto counted(const String &style) -> Whole {
  const DEVELOPER::Control &control = DEVELOPER::chosen();
  if (::count.of == control && ::count.style == style) return ::count.others;
  Whole wearing = 0;
  for (const GUI::Entry &entry : GUI::GET::roster(VIEWS::sheet()))
    wearing += entry.style == style ? 1 : 0;
  ::count = {control, style, wearing == 0 ? 0 : wearing - 1};
  return ::count.others;
}

auto stated(const String &style) -> Vector<Stated> {
  Vector<Stated> rows;
  const GUI::Handle page = DEVELOPER::page(DEVELOPER::chosen());
  for (const String &token : GUI::GET::stated(page, style.c_str())) {
    const Whole join = token.find(::JOIN);
    rows.push_back({token.substr(0, join), token.substr(join + 1)});
  }
  rows.resize(::ROWS);
  return rows;
}

void renamed(const String &shown) {
  String run;
  if (PANEL::typed(::NAME, run)) {
    if (SHEET::style(run) != nullptr)
      DEVELOPER::NODE::turn(DEVELOPER::NODE::STYLE, run);
    else
      DEVELOPER::say(TEXT::fill("developer.unstyled", run));
  }
  PANEL::write(::NAME, shown);
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::PANEL::style() {
  const GUI::Handle panel = DEVELOPER::panel();
  if (!GUI::GET::visibility(panel, ::BODY)) return;
  ::renamed(NODE::shown(NODE::STYLE));
  const String style = NODE::shown(NODE::STYLE);
  GUI::set(panel, ::SHARED, GUI::Text{TEXT::fill(::SHARED, ::counted(style))});
  const Vector<Stated> rows = ::stated(style);
  for (Whole at = 0; at < ::ROWS; ++at) row(at, style, rows[at]);
  const auto found = std::ranges::find(rows, picked(), &Stated::key);
  GFX::Color colour;
  const Flag inked = found != rows.end() && read(found->value, colour);
  if (!inked) picked().clear();
  String value = inked ? found->value : String();
  if (coloured(value)) proposed(style, *found, value);
}
