// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>

#include "../commands.hpp"
#include "../transport.hpp"
#include "views.cycle.hpp"
#include "views.flags.internal.hpp"

namespace {
using namespace SOUND;
namespace FLAGS = SOUND::VIEWS::FLAGS;
using VIEWS::Cloth;

constexpr STRING::Hot LINE = "wash {} {} {} alpha {}";
constexpr STRING::Hot SHOWN = "shown";
constexpr STRING::Hot HIDDEN = "hidden";
constexpr Float BYTE = 255.0f;
constexpr STRING::Hot IDLE = "cycleidle";
constexpr Flag UNDER = false;
constexpr Flag WORDED = true, CLOSING = true;

void lay(const String &span, GUI::Position from, GUI::Position to, Float down) {
  const GUI::Handle page = VIEWS::document();
  GUI::set(page, span.c_str(), GUI::Visibility{true});
  GUI::set(page, span.c_str(), GUI::Position{from.x, from.y + down});
  GUI::set(page, span.c_str(), GUI::Extent{to.x - from.x, VIEWS::BAND});
}

void washes(SHELL::Session &session) {
  const GUI::Handle page = VIEWS::document();
  for (const FLAGS::Seat &seat : FLAGS::stood())
    for (Whole at = 0; at < seat.loops; ++at) {
      const String id =
        FLAGS::numbered(seat.strip, VIEWS::CYCLE, at) + "." + FLAGS::SPAN;
      const Flag shown = GUI::GET::visibility(page, id.c_str());
      const Float alpha = GUI::GET::color(page, id.c_str()).a;
      session.print(
        std::format(
          ::LINE, seat.strip, at, shown ? ::SHOWN : ::HIDDEN,
          Whole(std::lround(alpha * ::BYTE))));
    }
}

}  // namespace

auto SOUND::VIEWS::washed(Whole at) -> STRING::Hot {
  const Setting &setting = TRANSPORT::held();
  const Span force = TRANSPORT::cycled();
  const Flag wraps = setting.looping &&
                     framed(setting.loops[at].from) == force.from &&
                     framed(setting.loops[at].to) == force.to;
  return wraps ? CYCLE : ::IDLE;
}

void SOUND::VIEWS::FLAGS::washes(
  const Seat &seat, const Laid &laid, Float down, Vector<Cloth> &row) {
  const Vector<Span> &loops = TRANSPORT::held().loops;
  const Vector<Span> drawn = VIEWS::loops();
  for (Whole at = 0; at < loops.size(); ++at) {
    const GUI::Position from = placed(laid, framed(loops[at].from));
    const GUI::Position to = placed(laid, framed(loops[at].to), ::CLOSING);
    const String id = numbered(seat.strip, CYCLE, at);
    const String span = id + "." + SPAN;
    ::lay(
      span, placed(laid, framed(drawn[at].from)),
      placed(laid, framed(drawn[at].to), ::CLOSING), down);
    GUI::set(document(), span.c_str(), GUI::Style{washed(at)});
    const Flight opens{
      .place = from.x,
      .shown = !seat.still,
      .above = ::UNDER,
      .worded = ::WORDED,
      .down = from.y,
      .free = laid.shut != nullptr};
    row.push_back({id + "." + OPENED, opens, id, loops[at].text});
    const Flight closes{
      .place = to.x,
      .shown = !seat.still,
      .closing = true,
      .above = ::UNDER,
      .down = to.y,
      .free = laid.shut != nullptr};
    row.push_back({id + "." + CLOSED, closes});
  }
}

namespace {

[[maybe_unused]] const Flag offered =
  COMMANDS::offer({{"washes", "", ::washes}});

}  // namespace
