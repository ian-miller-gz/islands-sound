// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/tip.hpp>

#include "../../boards.hpp"
#include "../../stage.hpp"
#include "../../text.hpp"
#include "mixer.internal.hpp"
#include "mixer.scale.hpp"

namespace {
using namespace SOUND;
namespace MIXER = SOUND::VIEWS::MIXER;

struct Widget {
  STRING::Hot name, kind, style;
  STRING::Hot hint = "", text = "";
};

constexpr Widget WIDGETS[] = {
  {"colour", "panel", "trace"},
  {"name", "button", "icon", "mixer.name"},
  {"pan", "dial", "knob", "mixer.pan"},
  {"mute", "button", "icon", "ribbon.mute", "ribbon.mute"},
  {"solo", "button", "icon", "ribbon.solo", "ribbon.solo"},
  {"slot", "panel", "faderslot"},
  {"clip", "button", "meterbed", "mixer.clip"},
  {"volume", "dial", "knob", "mixer.volume"}};

constexpr STRING::Hot SLOT = "slot", CAP = "slot.cap", MARK = "slot.cap.mark";

void hang(
  GUI::Handle page, const String &parent, const String &id,
  const Widget &widget) {
  BOARDS::place(page, parent.c_str(), widget.kind, id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{widget.style});
  GUI::set(page, id.c_str(), GUI::Size{MIXER::LETTER});
  if (widget.text[0] != '\0')
    GUI::set(page, id.c_str(), GUI::Text{TEXT::get(widget.text)});
  if (widget.hint[0] != '\0')
    GUI::TIP::note(
      page, id.c_str(), TEXT::get(String(widget.hint) + GUI::TIP::HINT));
}

void scale(GUI::Handle page, const String &id) {
  for (Whole at = 0; at < std::size(MIXER::MARKS); ++at) {
    const String line = std::format("{}.line.{}", id, at);
    const String mark = std::format("{}.mark.{}", id, at);
    ::hang(page, id, line, {"", "panel", "hairline"});
    ::hang(page, id, mark, {"", "label", "muted"});
    GUI::set(
      page, mark.c_str(), GUI::Text{std::format("{:g}", MIXER::MARKS[at])});
  }
}

void fader(GUI::Handle page, const String &id) {
  const String slot = id + "." + ::SLOT, cap = id + "." + ::CAP;
  ::hang(page, slot, cap, {"", "grip", "fadercap", "mixer.fader"});
  GUI::set(page, cap.c_str(), GUI::Axis{});
  ::hang(page, cap, id + "." + ::MARK, {"", "panel", "handle"});
}

}  // namespace

void SOUND::VIEWS::MIXER::build(GUI::Handle page, const String &id) {
  BOARDS::place(page, board().c_str(), "panel", id, {}, {});
  ::scale(page, id);
  for (const ::Widget &widget : ::WIDGETS)
    ::hang(page, id, id + "." + widget.name, widget);
  ::fader(page, id);
  LEVELS::BARS::build(page, id, id + ".meter");
}
