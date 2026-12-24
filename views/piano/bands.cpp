// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/rows.hpp>

#include "../../boards.hpp"
#include "piano.internal.hpp"
#include "piano.keys.hpp"
#include "piano.washes.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot STEM = "key";
constexpr Float ORIGIN = 0.0f;
constexpr Float SPARE = 0.5f;

VIEWS::Sided<Whole> stood;
VIEWS::Sided<Whole> born;
VIEWS::Sided<Whole> rowed;
VIEWS::Sided<Float> reach;
VIEWS::Sided<Vector<Key>> worn;

void seat(GUI::Handle page, Whole section, const VIEWS::ROLL::Keyed &laid) {
  for (Whole pitch = 0; pitch <= VIEWS::ROLL::HIGHEST; ++pitch) {
    const String id = VIEWS::ROLL::sectioned(::STEM, section, pitch);
    BOARDS::place(
      page, VIEWS::ROLL::board().c_str(), "panel", id,
      {laid.from, VIEWS::ROLL::ROWS::lane(pitch, laid.key.at)},
      {laid.to - laid.from, VIEWS::ROLL::STEP});
    GUI::set(
      page, id.c_str(),
      GUI::Style{VIEWS::ROLL::dressed(pitch, laid.key).c_str()});
    GUI::set(page, id.c_str(), GUI::Depth{VIEWS::ROLL::RULED});
  }
}

void strike(GUI::Handle page, Whole section) {
  for (Whole pitch = 0; pitch <= VIEWS::ROLL::HIGHEST; ++pitch)
    BOARDS::drop(page, VIEWS::ROLL::sectioned(::STEM, section, pitch));
}

void relaid(GUI::Handle page, const Vector<VIEWS::ROLL::Keyed> &sections) {
  for (Whole section = sections.size(); section < ::stood(); ++section)
    ::strike(page, section);
  for (Whole section = 0; section < sections.size(); ++section) {
    if (section >= ::stood() || section == 0 && ::stood() == 0) {
      ::seat(page, section, sections[section]);
      continue;
    }
    for (Whole pitch = 0; pitch <= VIEWS::ROLL::HIGHEST; ++pitch)
      GUI::set(
        page, VIEWS::ROLL::sectioned(::STEM, section, pitch).c_str(),
        GUI::Style{VIEWS::ROLL::dressed(pitch, sections[section].key).c_str()});
  }
  ::stood() = sections.size();
  VIEWS::ROLL::ROWS::banded(page, ::STEM, sections);
}

auto fresh() -> Flag {
  if (!VIEWS::reborn(::born())) return false;
  ::stood() = 0;
  ::reach() = ::ORIGIN;
  ::worn().clear();
  return true;
}

}  // namespace

void SOUND::VIEWS::ROLL::SHED::keys() {
  const GUI::Handle page = document();
  if (::fresh()) return;
  for (Whole section = 0; section < ::stood(); ++section)
    ::strike(page, section);
  ::stood() = 0;
}

void SOUND::VIEWS::ROLL::keys() {
  const GUI::Handle page = document();
  ::fresh();
  const Flag moved = rekeyed(::worn());
  const Float grew = GUI::SAC::ROWS::reach(
    ::reach(), GUI::NGA::GET::pan(page, board().c_str()).x, window().w,
    ::SPARE);
  const Flag grown = grew > ::reach();
  ::reach() = grew;
  const Vector<Keyed> sections = keyed(::reach());
  const Flag rowed = ROWS::moved(::rowed());
  if (::stood() == 0 || moved) return ::relaid(page, sections);
  if (rowed) ROWS::banded(page, ::STEM, sections);
  if (!grown) return;
  const Keyed &last = sections.back();
  for (Whole pitch = 0; pitch <= HIGHEST; ++pitch)
    GUI::set(
      page, sectioned(::STEM, sections.size() - 1, pitch).c_str(),
      GUI::Extent{last.to - last.from, STEP});
}

auto SOUND::VIEWS::ROLL::GET::reach() -> Float { return ::reach(); }
