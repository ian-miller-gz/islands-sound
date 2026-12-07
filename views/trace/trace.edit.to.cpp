// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <variant>

#include "../../commands.hpp"
#include "../../kind.hpp"
#include "../../text.hpp"
#include "../views.letters.hpp"
#include "trace.edit.hpp"
#include "trace.edit.to.hpp"

namespace {
using namespace SOUND;
namespace EDIT = SOUND::VIEWS::TRACE::EDIT;
namespace TO = SOUND::VIEWS::TRACE::EDIT::TO;

constexpr STRING::Hot CHECK = "check";
constexpr STRING::Hot NAMED = "name";
constexpr STRING::Hot DETAIL = "detail";
constexpr STRING::Hot TICK = "✓";
constexpr STRING::Hot LIT = "ink";
constexpr STRING::Hot DIM = "muted";
constexpr STRING::Hot CHANNEL = "trace.edit.to.channel";
constexpr STRING::Hot JOIN = ", ";

auto named(Whole channel) -> String {
  return TEXT::fill(::CHANNEL, EDIT::spoken(channel));
}

auto joined(const TO::Grouped &row) -> String {
  String names;
  for (const String &name : row.holders)
    names += names.empty() ? name : ::JOIN + name;
  return names;
}

auto id(const String &cell, STRING::Hot part) -> String {
  return std::format("{}.{}", cell, part);
}

void written(
  GUI::Handle page, const String &cell, Flag checked, const String &name) {
  GUI::set(page, ::id(cell, ::CHECK).c_str(), GUI::Text{checked ? ::TICK : ""});
  GUI::set(page, ::id(cell, ::NAMED).c_str(), GUI::Text{name});
}

void written(
  GUI::Handle page, const String &cell, const TO::Aim &aim,
  const TO::Grouped &row) {
  ::written(page, cell, aim.channel == row.channel, ::named(row.channel));
  VIEWS::LETTERS::fit(page, ::id(cell, ::DETAIL).c_str(), ::joined(row));
  GUI::set(page, ::id(cell, ::DETAIL).c_str(), GUI::Style{::DIM});
}

void written(
  GUI::Handle page, const String &cell, const TO::Aim &, const TO::Taker &row) {
  ::written(page, cell, row.wired, VIEWS::named(row.node));
  const String detail = row.channel == NONE ? String() : ::named(row.channel);
  GUI::set(page, ::id(cell, ::DETAIL).c_str(), GUI::Text{detail});
  GUI::set(
    page, ::id(cell, ::DETAIL).c_str(), GUI::Style{row.heard ? ::LIT : ::DIM});
}

void took(GUI::Handle page, const TO::Aim &aim) {
  if (!GUI::GET::activated(page, TO::LIST)) return;
  const Vector<TO::Row> rows = TO::rows(aim);
  const Whole row = GUI::GET::cursor(page, TO::LIST);
  if (row >= rows.size()) return;
  const STRING::Hot note = std::visit(
    [&](const auto &each) { return TO::pressed(aim, each); }, rows[row]);
  GUI::set(page, EDIT::NOTE, GUI::Text{note});
}

void wrote(GUI::Handle page, const TO::Aim &aim) {
  const Vector<TO::Row> rows = TO::rows(aim);
  GUI::set(page, TO::LIST, GUI::Rows{rows.size()});
  const Whole first = GUI::GET::first(page, TO::LIST);
  for (Whole row = 0; first + row < rows.size(); ++row) {
    const String cell = std::format("{}.{}", TO::LIST, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    std::visit(
      [&](const auto &each) { ::written(page, cell, aim, each); },
      rows[first + row]);
  }
}

}  // namespace

void SOUND::VIEWS::TRACE::EDIT::routed(GUI::Handle page) {
  if (!KIND::channelled(held()->kind))
    return void(GUI::set(page, TO::LIST, GUI::Rows{0}));
  ::took(page, TO::aimed());
  ::wrote(page, TO::aimed());
}

auto SOUND::VIEWS::TRACE::routing(GUI::Handle page) -> Flag {
  EDIT::routed(page);
  return EDIT::channelling(page);
}
