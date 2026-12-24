// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "piano.pips.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace HEADS = SOUND::VIEWS::ROLL::HEADS;

struct Glyph {
  Float size = 0.0f, wide = 0.0f, x = 0.0f, y = 0.0f;
};
constexpr auto inked(const ROLL::Ink &ink) -> Glyph {
  return {
    ROLL::EM, (ink.west + ink.wide) * ROLL::EM,
    (ink.west + ROLL::HALF * ink.wide) * ROLL::EM,
    (ROLL::BASELINE - ink.rise) * ROLL::EM};
}
constexpr Glyph HEADED = ::inked(ROLL::INK);
constexpr Glyph MARKED = {24.0f, 12.4f, 6.2f, 13.1f};
constexpr Glyph STRESSED = ::inked({0.05f, 0.416f, -0.146f});
constexpr Glyph BRACKETED = ::inked({0.05f, 0.513f, 0.1425f});
constexpr Float MIDDLE = ROLL::HALF * ROLL::SPACE;
constexpr auto lettered(STRING::Hot name, const Glyph &glyph) -> HEADS::Child {
  return {
    name,
    "label",
    {::MIDDLE - glyph.x, ::MIDDLE - glyph.y},
    {glyph.wide, glyph.size},
    glyph.size};
}

}  // namespace

const SOUND::VIEWS::ROLL::HEADS::Child SOUND::VIEWS::ROLL::HEADS::HEAD =
  ::lettered("head", ::HEADED);
const SOUND::VIEWS::ROLL::HEADS::Child SOUND::VIEWS::ROLL::HEADS::MARK =
  ::lettered("mark", ::MARKED);
const SOUND::VIEWS::ROLL::HEADS::Child SOUND::VIEWS::ROLL::HEADS::ACCENT =
  ::lettered("accent", ::STRESSED);
const SOUND::VIEWS::ROLL::HEADS::Child SOUND::VIEWS::ROLL::HEADS::GHOST =
  ::lettered("ghost", ::BRACKETED);
namespace {

const HEADS::Child *const CHILDREN[] = {
  &HEADS::HEAD, &HEADS::MARK, &HEADS::ACCENT, &HEADS::GHOST};

}  // namespace

auto SOUND::VIEWS::ROLL::HEADS::named(Whole row, const Child &child) -> String {
  return GUI::SAC::SEAT::named(board().c_str(), row) + "." + child.name;
}

void SOUND::VIEWS::ROLL::HEADS::stand(GUI::Handle page, Whole row) {
  const String plate = GUI::SAC::SEAT::named(board().c_str(), row);
  for (const Child *child : ::CHILDREN) {
    const String id = named(row, *child);
    BOARDS::place(page, plate.c_str(), child->kind, id, child->at, {});
    GUI::set(page, id.c_str(), GUI::Size{child->letter});
  }
}

void SOUND::VIEWS::ROLL::HEADS::drop(GUI::Handle page, Whole row) {
  for (const Child *child : ::CHILDREN) BOARDS::drop(page, named(row, *child));
}
