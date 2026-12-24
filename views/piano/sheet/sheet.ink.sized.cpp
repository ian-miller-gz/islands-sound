// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"

namespace {
using namespace SOUND;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;

void scale(INK::Glyph &one, Float size) {
  one.x *= size;
  one.y *= size;
  one.size *= size;
}

void scale(INK::Block &one, Float size) {
  one.x *= size;
  one.y *= size;
  one.wide *= size;
  one.deep *= size;
}

void scale(INK::Line &one, Float size) {
  one.x *= size;
  one.y *= size;
  one.across *= size;
  one.down *= size;
  one.weight *= size;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::INK::own(const Row &row) -> Row {
  Row own = row;
  own.north /= row.size;
  own.deep /= row.size;
  own.top /= row.size;
  own.size /= row.size;
  return own;
}

void SOUND::VIEWS::ROLL::SHEET::INK::sized(Page &page, Float size) {
  for (Glyph &one : page.glyphs) ::scale(one, size);
  for (Block &one : page.blocks) ::scale(one, size);
  for (Line &one : page.lines) ::scale(one, size);
}
