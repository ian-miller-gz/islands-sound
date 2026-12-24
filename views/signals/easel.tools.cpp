// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "signals.bend.hpp"
#include "signals.panel.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MODE = "draw";
constexpr STRING::Hot LAYS = "place";
constexpr STRING::Hot DRAW = "signals.draw";
constexpr STRING::Hot PICK = "signals.pick";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot MIXED = "dimmed";
constexpr STRING::Hot PLAIN = "icon";
constexpr STRING::Hot DRAWN = "drawn";
constexpr STRING::Hot CHOSEN = "chosen";

VIEWS::WINDOWS::Each<Flag> drawing{false};
VIEWS::WINDOWS::Each<Whole> shape{SHAPE::LINE};

auto worded() -> STRING::Hot {
  return VIEWS::SIGNALS::continuous() ? ::MODE : ::LAYS;
}

auto aimed() -> Vector<VIEWS::SIGNALS::Leaving> {
  if (::drawing()) return {};
  return VIEWS::SIGNALS::joined(VIEWS::SIGNALS::chosen());
}

void taken(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::PICK)) ::drawing() = false;
  if (GUI::GET::clicked(page, ::DRAW)) ::drawing() = true;
  for (const VIEWS::SIGNALS::Shape &tool : VIEWS::SIGNALS::shapes()) {
    if (!GUI::GET::clicked(page, tool.id)) continue;
    const Vector<VIEWS::SIGNALS::Leaving> segments = ::aimed();
    if (segments.empty()) ::shape() = tool.shape;
    VIEWS::SIGNALS::reshape(segments, tool.shape);
  }
}

auto worn(const Vector<VIEWS::SIGNALS::Leaving> &segments, Whole shape)
  -> STRING::Hot {
  if (segments.empty()) return shape == ::shape() ? ::MARKED : ::PLAIN;
  const Whole wearing = VIEWS::SIGNALS::wearing(segments, shape);
  if (wearing == 0) return ::PLAIN;
  return wearing == segments.size() ? ::MARKED : ::MIXED;
}

void worn(GUI::Handle page) {
  const Flag pencil = ::drawing();
  GUI::set(page, ::PICK, GUI::Style{pencil ? ::PLAIN : ::MARKED});
  GUI::set(page, ::DRAW, GUI::Style{pencil ? ::MARKED : ::PLAIN});
  const Flag shown = VIEWS::SIGNALS::continuous();
  const Vector<VIEWS::SIGNALS::Leaving> segments = ::aimed();
  for (const VIEWS::SIGNALS::Shape &tool : VIEWS::SIGNALS::shapes()) {
    GUI::set(page, tool.id, GUI::Style{::worn(segments, tool.shape)});
    GUI::set(page, tool.id, GUI::Visibility{shown});
  }
}

}  // namespace

void SOUND::VIEWS::SIGNALS::drawn(Flag pencil) { ::drawing() = pencil; }

auto SOUND::VIEWS::SIGNALS::EASEL::drawing() -> Flag { return ::drawing(); }

auto SOUND::VIEWS::SIGNALS::EASEL::shape() -> Whole { return ::shape(); }

void SOUND::VIEWS::SIGNALS::EASEL::doors() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  ::taken(page);
  ::worn(page);
}

void SOUND::VIEWS::SIGNALS::EASEL::doors(SHELL::Session &session) {
  String said;
  const Vector<VIEWS::SIGNALS::Leaving> segments = ::aimed();
  for (const VIEWS::SIGNALS::Shape &tool : shapes())
    if (String(::worn(segments, tool.shape)) != ::PLAIN)
      said += std::format(" {}", SHAPE::spoken(tool.shape));
  session.print(
    std::format("shapes {}{}", segments.empty() ? ::DRAWN : ::CHOSEN, said));
}

void SOUND::VIEWS::SIGNALS::EASEL::stand(GUI::Handle page) {
  const String held = board();
  VIEWS::draw(
    ::drawing()
      ? GUI::SAC::STROKE::
          Mode{held.c_str(), ::worded(), {across(grain()), STEP}, GUI::SAC::STROKE::Mode::BOARD}
      : GUI::SAC::STROKE::Mode{});
  GUI::SAC::CARRY::watch(
    page, ::drawing() ? GUI::SAC::CARRY::Watch{} : watched());
}
