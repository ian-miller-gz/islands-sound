// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../boards.hpp"
#include "../../kind.hpp"
#include "../views.kinds.hpp"
#include "graph.seat.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot INKED = "slabink";

}  // namespace

auto SOUND::VIEWS::WIRED::worded(const Port &worn) -> String {
  const String kind(KIND::spoken(worn.kind));
  if (worn.kind != KIND::DATA || worn.type.empty()) return kind;
  return std::format("{}.{}", kind, worn.type);
}

void SOUND::VIEWS::WIRED::title(
  const String &box, const GUI::Position &at, const GUI::Extent &band,
  Float letter) {
  const GUI::Handle page = VIEWS::document();
  const String id = std::format("{}.{}", box, NAME);
  BOARDS::place(page, box.c_str(), "label", id, at, band);
  GUI::set(page, id.c_str(), GUI::Style{::INKED});
  GUI::set(page, id.c_str(), GUI::Size{letter});
}

void SOUND::VIEWS::WIRED::subtitle(
  const String &box, const GUI::Position &at, const GUI::Extent &band,
  Float letter) {
  const GUI::Handle page = VIEWS::document();
  const String id = std::format("{}.{}", box, DEVICE);
  BOARDS::place(page, box.c_str(), "label", id, at, band);
  GUI::set(page, id.c_str(), GUI::Style{::INKED});
  GUI::set(page, id.c_str(), GUI::Size{letter});
  unworn(box);
}

void SOUND::VIEWS::WIRED::label(
  const String &box, const String &socket, const GUI::Position &at,
  const GUI::Extent &size, Float letter, const Port &worn) {
  const GUI::Handle page = VIEWS::document();
  const String id = std::format("{}.{}", socket, SEAT::LABELLED);
  const String said = worn.type.empty()
                        ? KINDS::called(worn.name, worn.kind)
                        : std::format("{}:{}", worn.name, worn.type);
  BOARDS::place(page, box.c_str(), "label", id, at, size);
  GUI::set(page, id.c_str(), GUI::Style{::INKED});
  GUI::set(page, id.c_str(), GUI::Size{letter});
  GUI::set(
    page, id.c_str(),
    GUI::Text{LETTERS::cropped(said, size.w, letter).c_str()});
}
