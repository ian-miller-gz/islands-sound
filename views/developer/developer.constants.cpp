// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "developer.panel.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace PANEL = DEVELOPER::PANEL;
using CONSTANTS::Constant;

constexpr STRING::Hot LIST = "developer.constants";
constexpr STRING::Hot RANGED = "developer.ranged";
constexpr STRING::Hot ROW = "{}.{}.{}";

void proposed(const Constant &constant, Float value) {
  const Float grain = CONSTANTS::grain(constant);
  const Float held = std::clamp(
    std::round(value / grain) * grain, constant.least, constant.most);
  PROPOSALS::propose(
    {.what = PROPOSALS::CONSTANT,
     .id = constant.key,
     .before = DEVELOPER::number(constant.resting),
     .after = DEVELOPER::number(held),
     .where = constant.where});
}

void dialled(const String &dial, const Constant &constant) {
  const GUI::Handle panel = DEVELOPER::panel();
  String run;
  Float value = 0.0f;
  if (GUI::GET::dialled(panel, dial.c_str()))
    ::proposed(constant, GUI::GET::value(panel, dial.c_str()));
  else if (PANEL::typed(dial, run) && DEVELOPER::number(run, value))
    ::proposed(constant, value);
  GUI::set(
    panel, dial.c_str(),
    GUI::Dial{
      .least = constant.least,
      .most = constant.most,
      .resting = constant.resting});
  if (!GUI::GET::held(panel))
    GUI::set(panel, dial.c_str(), GUI::Value{constant.value});
  PANEL::write(dial, DEVELOPER::number(constant.value));
}

void laid(Whole seat, const Constant &constant) {
  const GUI::Handle panel = DEVELOPER::panel();
  const auto cell = [seat](STRING::Hot part) {
    return std::format(::ROW, ::LIST, seat, part);
  };
  const String name = cell("name"), dial = cell("dial");
  const String restore = cell("restore");
  if (GUI::GET::clicked(panel, restore.c_str()))
    ::proposed(constant, constant.resting);
  ::dialled(dial, constant);
  GUI::set(panel, name.c_str(), GUI::Text{constant.name});
  GUI::set(
    panel, restore.c_str(),
    GUI::Visibility{constant.value != constant.resting});
  GUI::TIP::note(
    panel, name.c_str(),
    TEXT::fill(
      ::RANGED, constant.key, constant.where, DEVELOPER::number(constant.least),
      DEVELOPER::number(constant.most), DEVELOPER::number(constant.resting)));
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::PANEL::constants() {
  if (paged() != PAGE::CONSTANT) return;
  const GUI::Handle panel = DEVELOPER::panel();
  const Vector<const Constant *> &rows = SOUND::CONSTANTS::roster();
  GUI::set(panel, ::LIST, GUI::Rows{rows.size()});
  const Whole first = GUI::GET::first(panel, ::LIST);
  const Whole window = GUI::GET::window(panel, ::LIST);
  for (Whole seat = 0; seat < window && first + seat < rows.size(); ++seat)
    ::laid(seat, *rows[first + seat]);
}
