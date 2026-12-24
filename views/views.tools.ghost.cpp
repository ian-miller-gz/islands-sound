// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "views.tools.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot GHOST = "tools.ghost.{}";
constexpr STRING::Hot VEIL = "tools.veil";
constexpr STRING::Hot LABEL = "label";
constexpr Whole COUNT = 32;
constexpr Float OVER = 2.75f;
constexpr Float ADVANCE = 0.5172f;
constexpr Float WHOLE = 1.0f;
constexpr Whole TAIL = 0x80, LEAD = 0xC0;

struct Ghosts {
  Whole born = 0, standing = 0;
  Flag built = false, veiled = false;
  GFX::Color inks[COUNT] = {};
};

VIEWS::WINDOWS::Each<Ghosts> ghosts;

auto named(Whole at) -> String { return std::format(::GHOST, at); }

auto fresh() -> ::Ghosts & {
  ::Ghosts &held = ::ghosts();
  if (VIEWS::reborn(held.born)) held = {.born = held.born};
  return held;
}

void build(GUI::Handle page) {
  ::Ghosts &held = ::fresh();
  if (held.built) return;
  for (Whole at = 0; at < ::COUNT; ++at) {
    const String id = ::named(at);
    GUI::NODES::create(page, VIEWS::TOOLS::PALETTE, ::LABEL, id.c_str());
    GUI::set(page, id.c_str(), GUI::Visibility{false});
    GUI::set(page, id.c_str(), GUI::Depth{::OVER});
  }
  held.built = true;
}

auto letters(const String &text) -> Float {
  return Float(std::ranges::count_if(text, [](char byte) {
    return (Whole(byte) & ::LEAD) != ::TAIL;
  }));
}

auto labelled(const String &id) -> Flag {
  return std::ranges::any_of(
    VIEWS::TOOLS::parts(), [&](const VIEWS::TOOLS::Part &part) {
      return part.id == id && part.kind == ::LABEL;
    });
}

auto seated(GUI::Handle page, const String &id, Flag west) -> GUI::Position {
  const GUI::Position home = GUI::GET::origin(page, VIEWS::TOOLS::PALETTE);
  const GUI::Position at = GUI::GET::origin(page, id.c_str());
  const GUI::Extent box = GUI::GET::measured(page, id.c_str());
  if (west) return {at.x - home.x, at.y - home.y};
  const Float size = GUI::GET::size(page, id.c_str());
  const Float run =
    ::letters(GUI::GET::text(page, id.c_str())) * ::ADVANCE * size;
  return {
    at.x - home.x + (box.w - run) / 2.0f,
    at.y - home.y + (box.h - size) / 2.0f};
}

void copied(GUI::Handle page, const String &from, Whole at) {
  const String to = ::named(at);
  const Flag label = ::labelled(from);
  GUI::set(page, to.c_str(), GUI::Text{GUI::GET::text(page, from.c_str())});
  GUI::set(page, to.c_str(), GUI::Size{GUI::GET::size(page, from.c_str())});
  GUI::set(page, to.c_str(), ::seated(page, from, label));
  GUI::set(page, to.c_str(), GUI::GET::measured(page, from.c_str()));
  GUI::set(page, to.c_str(), GUI::Visibility{true});
  ::ghosts().inks[at] = label ? GUI::GET::color(page, from.c_str())
                              : GUI::GET::edge(page, from.c_str());
}

void inked(GUI::Handle page, const String &id, GFX::Color ink, Float share) {
  ink.a *= share;
  GUI::set(page, id.c_str(), ink);
}

}  // namespace

void SOUND::VIEWS::TOOLS::ghost(GUI::Handle page, const Vector<String> &ids) {
  ::build(page);
  ::Ghosts &held = ::ghosts();
  const Whole count = std::min(Whole(ids.size()), ::COUNT);
  for (Whole at = 0; at < count; ++at) ::copied(page, ids[at], at);
  for (Whole at = count; at < held.standing; ++at)
    GUI::set(page, ::named(at).c_str(), GUI::Visibility{false});
  held.standing = count;
  held.veiled = true;
  GUI::set(page, ::VEIL, GUI::Visibility{true});
}

void SOUND::VIEWS::TOOLS::fade(GUI::Handle page, Float share) {
  ::Ghosts &held = ::fresh();
  if (!held.veiled) return;
  const Float left = ::WHOLE - share;
  ::inked(page, ::VEIL, GUI::GET::color(page, PALETTE), left);
  for (Whole at = 0; at < held.standing; ++at)
    ::inked(page, ::named(at), held.inks[at], left);
  if (left > 0.0f) return;
  GUI::set(page, ::VEIL, GUI::Visibility{false});
  for (Whole at = 0; at < held.standing; ++at)
    GUI::set(page, ::named(at).c_str(), GUI::Visibility{false});
  held.standing = 0;
  held.veiled = false;
}
