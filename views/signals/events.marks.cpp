// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../views.letters.hpp"
#include "signals.events.hpp"

namespace {
using namespace SOUND;
namespace SIGNALS = SOUND::VIEWS::SIGNALS;
namespace EVENTS = SOUND::VIEWS::SIGNALS::EVENTS;

constexpr STRING::Hot NODE = "node";
constexpr STRING::Hot LABEL = "label";
constexpr STRING::Hot PLATE = "platelogic";
constexpr STRING::Hot INK = "slabink";
constexpr STRING::Hot NAME = ".name";
constexpr Float TOP = 9.0f, TALL = 22.0f, PAD = 4.0f, LIFT = 4.0f;
constexpr Float LETTER = 13.0f, LEAST = 20.0f;

struct Drawn {
  Vector<EVENTS::Mark> marks;
  Float scale = 0.0f;
  Whole stood = 0, born = 0;
};
VIEWS::Sided<Drawn> drawn;

auto seat(Whole n) -> String { return GUI::SAC::SEAT::named(EVENTS::MARK, n); }

void build(GUI::Handle page, Whole count) {
  for (Whole n = ::drawn().stood; n-- > count;) {
    BOARDS::drop(page, ::seat(n) + ::NAME);
    BOARDS::drop(page, ::seat(n));
  }
  for (Whole n = ::drawn().stood; n < count; ++n) {
    const String id = ::seat(n), name = id + ::NAME;
    BOARDS::place(page, EVENTS::STRIP, ::NODE, id, {}, {});
    GUI::set(page, id.c_str(), GUI::Style{::PLATE});
    BOARDS::place(page, id.c_str(), ::LABEL, name, {}, {});
    GUI::set(page, name.c_str(), GUI::Style{::INK});
  }
  ::drawn().stood = count;
}

void laid(GUI::Handle page, Whole n, const EVENTS::Mark &mark, Float scale) {
  const Float room =
    (SIGNALS::across(mark.until) - SIGNALS::across(mark.at)) * scale;
  const String shown =
    VIEWS::LETTERS::cropped(mark.text, room - ::PAD - ::PAD, ::LETTER);
  const Float inked =
    Float(UNICODE::columns(shown)) * VIEWS::LETTERS::ADVANCE * ::LETTER +
    ::PAD + ::PAD;
  const Float wide = std::max(::LEAST, std::min(room, inked));
  const String id = ::seat(n), name = id + ::NAME;
  GUI::set(page, id.c_str(), GUI::Position{SIGNALS::across(mark.at), ::TOP});
  GUI::set(page, id.c_str(), GUI::Extent{wide / scale, ::TALL});
  GUI::set(page, name.c_str(), GUI::Position{::PAD / scale, ::LIFT});
  GUI::set(
    page, name.c_str(),
    GUI::Extent{(wide - ::PAD - ::PAD) / scale, ::TALL - ::LIFT - ::LIFT});
  GUI::set(page, name.c_str(), GUI::Size{::LETTER / scale});
  GUI::set(page, name.c_str(), GUI::Text{shown});
}

}  // namespace

void SOUND::VIEWS::SIGNALS::EVENTS::compose(GUI::Handle page) {
  if (VIEWS::reborn(::drawn().born)) ::drawn() = {.born = ::drawn().born};
  const Vector<Mark> wanted = gathered();
  const Float scale = scaled();
  if (scale <= 0.0f) return;
  if (wanted == ::drawn().marks && scale == ::drawn().scale) return;
  if (wanted.size() != ::drawn().stood) ::build(page, wanted.size());
  for (Whole n = 0; n < wanted.size(); ++n) ::laid(page, n, wanted[n], scale);
  ::drawn().marks = wanted;
  ::drawn().scale = scale;
}

void SOUND::VIEWS::SIGNALS::EVENTS::forget() { ::drawn().marks.clear(); }

void SOUND::VIEWS::SIGNALS::EVENTS::shed() {
  if (VIEWS::reborn(::drawn().born)) ::drawn().stood = 0;
  ::build(document(), 0);
  ::drawn().marks.clear();
}
