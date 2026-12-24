// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/tip.hpp>

#include "../../boards.hpp"
#include "../../text.hpp"
#include "../views.letters.hpp"
#include "../views.tooltips.hpp"
#include "mixer.internal.hpp"

namespace {
using namespace SOUND;
namespace MIXER = SOUND::VIEWS::MIXER;
using MIXER::Send;

constexpr STRING::Hot TRACKS = "tracks.rows", ROUTES = "graph";
constexpr STRING::Hot SEND = "mixer.send", MORE = "mixer.more";
constexpr STRING::Hot SENT = "stripsend";

auto lined(const String &id, Whole at) -> String {
  return std::format("{}.row.{}", id, at);
}

void hang(GUI::Handle page, const String &id, const String &row, Whole at) {
  if (GUI::GET::extent(page, row.c_str()).w > 0.0f) return;
  BOARDS::place(
    page, id.c_str(), "button", row,
    {MIXER::PAD, MIXER::HEAD + Float(at) * MIXER::LINE},
    {MIXER::WIDE - 2.0f * MIXER::PAD, MIXER::LINE});
  GUI::set(page, row.c_str(), GUI::Size{MIXER::LETTER});
  GUI::set(page, row.c_str(), GUI::Style{::SENT});
}

void stated(GUI::Handle page, const String &row, const Send &send) {
  const String said = VIEWS::LETTERS::fit(page, row.c_str(), send.text);
  const String hint = VIEWS::TOOLTIPS::filled(::SEND);
  GUI::TIP::note(
    page, row.c_str(), said == send.text ? hint : send.text + "\n" + hint);
}

void more(GUI::Handle page, const String &row, Whole count) {
  GUI::set(
    page, row.c_str(), GUI::Text{TEXT::fill(::MORE, std::format("{}", count))});
  GUI::TIP::note(page, row.c_str(), VIEWS::TOOLTIPS::filled(::MORE));
}

}  // namespace

void SOUND::VIEWS::MIXER::sends(
  GUI::Handle page, const String &id, const Strip &strip, const Seat &seat) {
  const Whole count = strip.sends.size();
  for (Whole at = 0; at < seat.lines; ++at) {
    const String row = ::lined(id, at);
    ::hang(page, id, row, at);
    GUI::set(page, row.c_str(), GUI::Visibility{at < count});
    if (at >= count) continue;
    const Flag pressed = GUI::GET::clicked(page, row.c_str());
    if (at + 1 == seat.lines && count > seat.lines) {
      ::more(page, row, count - at);
      if (pressed) VIEWS::choose(::ROUTES);
      continue;
    }
    ::stated(page, row, strip.sends[at]);
    if (pressed)
      GUI::set(
        VIEWS::WINDOWS::face(), ::TRACKS, GUI::Cursor{strip.sends[at].track});
  }
  for (Whole at = seat.lines;
       GUI::GET::extent(page, ::lined(id, at).c_str()).w > 0.0f; ++at)
    GUI::set(page, ::lined(id, at).c_str(), GUI::Visibility{false});
}
