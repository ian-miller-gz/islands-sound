// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/tip.hpp>

#include "../score.hpp"
#include "trace/trace.face.hpp"
#include "views.crumbs.hpp"
#include "views.letters.hpp"
#include "views.tooltips.hpp"

namespace {
using namespace SOUND;

constexpr Whole DOORS = 4;
constexpr Float LETTER = 13.0f;
constexpr Float HALVED = 2.0f;
constexpr STRING::Hot CUT = "…";
constexpr STRING::Hot AIMED = "views.crumbs.3";

auto apart(Vector<String> parts) -> Vector<String> {
  for (Whole part = 0; part + 1 < parts.size(); ++part)
    parts[part] += VIEWS::CRUMBS::APART;
  return parts;
}

auto joined(const Vector<String> &parts) -> String {
  String whole;
  for (const String &part : parts) whole += part;
  return whole;
}

auto fitted(const Vector<String> &parts, Float room) -> Vector<String> {
  const String whole = ::joined(parts);
  const String line = VIEWS::LETTERS::cropped(whole, room, ::LETTER);
  if (line == whole) return parts;
  if (line.empty()) return {};
  const Whole kept = line.size() - String(::CUT).size();
  Vector<String> cut;
  for (Whole part = 0, at = 0; at < kept; at += parts[part++].size()) {
    const Flag inside = at + parts[part].size() < kept;
    cut.push_back(
      inside ? parts[part] : whole.substr(at, kept - at) + String(::CUT));
    if (!inside) break;
  }
  return cut;
}

auto wide(const String &text) -> Float {
  return Float(UNICODE::columns(text)) * VIEWS::LETTERS::ADVANCE * ::LETTER;
}

void seated(
  GUI::Handle page, const String &id, const String &text, GUI::Position at,
  Float deep) {
  if (GUI::GET::text(page, id.c_str()) != text)
    GUI::set(page, id.c_str(), GUI::Text{text});
  GUI::set(page, id.c_str(), at);
  GUI::set(page, id.c_str(), GUI::Extent{::wide(text), deep});
}

}  // namespace

void SOUND::VIEWS::CRUMBS::doors(
  GUI::Handle page, STRING::Hot strip, const Vector<String> &crumbs,
  Whole region) {
  const Vector<String> parts = ::apart(crumbs);
  const Float room =
    GUI::GET::measured(page, strip).w - ::HALVED * GUI::GET::pad(page, strip);
  const Vector<String> texts = ::fitted(parts, room);
  const String whole = texts == parts ? String() : ::joined(parts);
  const Whole aimed = TRACE::aimed(region);
  const GUI::Position base = GUI::GET::position(page, strip);
  const Float deep = GUI::GET::extent(page, strip).h;
  Float run = 0.0f;
  for (const String &text : texts) run += ::wide(text);
  Float at = base.x + (GUI::GET::measured(page, strip).w - run) / ::HALVED;
  for (Whole part = 0; part < ::DOORS; ++part) {
    const String id = std::format("{}.{}", strip, part);
    GUI::set(page, id.c_str(), GUI::Visibility{part < texts.size()});
    if (part >= texts.size()) continue;
    ::seated(page, id, texts[part], {at, base.y}, deep);
    const Flag told = whole.empty() && part == aimed;
    GUI::TIP::note(page, id.c_str(), told ? TOOLTIPS::filled(::AIMED) : whole);
    at += ::wide(texts[part]);
    if (GUI::GET::clicked(page, id.c_str())) TRACE::enter(region, part);
  }
}
