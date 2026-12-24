// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../../boards.hpp"
#include "../../../kind.hpp"
#include "sheet.page.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;

constexpr STRING::Hot INKS[] = {"staffink",   "staffecho",  "staffline",
                                "muted",      "staffspare", "staffchosen",
                                "staffloose", "clear"};
static_assert(SOUND::KIND::named(INKS));
constexpr Float OVER = 1.25f, SPARE = 1.25f;
constexpr Whole CLUSTER = 16;

auto named(Whole slot, STRING::Hot stem, Whole at) -> String {
  return std::format("{}.sheet.{}.{}.{}", ROLL::board(), slot, stem, at);
}

template <typename Mark>
struct Kind;
template <>
struct Kind<INK::Glyph> {
  static constexpr STRING::Hot STEM = "sign", NODE = "label";
};
template <>
struct Kind<INK::Block> {
  static constexpr STRING::Hot STEM = "bar", NODE = "panel";
};
template <>
struct Kind<INK::Line> {
  static constexpr STRING::Hot STEM = "line", NODE = "stroke";
};

template <typename Mark>
void grown(Whole slot, Vector<Mark> &held, Whole wanted) {
  if (wanted <= held.size()) return;
  const GUI::Handle page = VIEWS::document();
  const Whole count =
    (Whole(Float(wanted) * ::SPARE) / ::CLUSTER + 1) * ::CLUSTER;
  for (Whole at = held.size(); at < count; ++at) {
    const String id = ::named(slot, ::Kind<Mark>::STEM, at);
    BOARDS::place(page, ROLL::board().c_str(), ::Kind<Mark>::NODE, id, {}, {});
    GUI::set(page, id.c_str(), GUI::Depth{::OVER});
    GUI::set(page, id.c_str(), GUI::Style{::INKS[INK::NOTE]});
  }
  held.resize(count);
}

template <typename Mark>
void laid(Whole slot, Vector<Mark> &held, const Vector<Mark> &wanted) {
  ::grown(slot, held, wanted.size());
  const GUI::Handle page = VIEWS::document();
  for (Whole at = 0; at < held.size(); ++at) {
    const Mark &now = at < wanted.size() ? wanted[at] : Mark{};
    if (now == held[at]) continue;
    const String id = ::named(slot, ::Kind<Mark>::STEM, at);
    if (now.ink != held[at].ink)
      GUI::set(page, id.c_str(), GUI::Style{::INKS[now.ink]});
    SHEET::SLOT::write(page, id.c_str(), now);
    held[at] = now;
  }
}

template <typename Mark>
void shed(Whole slot, Vector<Mark> &held) {
  for (Whole at = 0; at < held.size(); ++at)
    BOARDS::drop(VIEWS::document(), ::named(slot, ::Kind<Mark>::STEM, at));
  held.clear();
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::SLOT::lay(
  Whole at, Slot &slot, const INK::Page &page) {
  ::laid(at, slot.glyphs, page.glyphs);
  ::laid(at, slot.blocks, page.blocks);
  ::laid(at, slot.lines, page.lines);
}

void SOUND::VIEWS::ROLL::SHEET::SLOT::drop(Whole at, Slot &slot) {
  ::shed(at, slot.glyphs);
  ::shed(at, slot.blocks);
  ::shed(at, slot.lines);
  slot = {};
}
