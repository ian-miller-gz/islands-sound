// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "piano.hands.hpp"
#include "piano.internal.hpp"

namespace {
using namespace SOUND;
namespace HANDS = SOUND::VIEWS::ROLL::HANDS;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr STRING::Hot SPANNED = "chosen {} span {} {}";
constexpr STRING::Hot BANDED = "chosen {} span none";

struct Span {
  Flag held = false;
  Whole from = 0, to = 0;
};

VIEWS::Sided<::Span> spans;

auto caught(const VIEWS::ROLL::Pip &pip, const ::Span &span) -> Flag {
  return pip.stock != NONE && pip.index != NONE && pip.at >= span.from &&
         pip.at <= span.to;
}

}  // namespace

void SOUND::VIEWS::ROLL::HANDS::spanned(GUI::Handle page) {
  const Stroke &hand = GET::stroke();
  if (!hand.lifted) return;
  ::spans() = {};
  if (!hand.target.empty() || !crossed()) return;
  const Whole one = SYSTEMS::timed(hand.from), other = SYSTEMS::timed(hand.to);
  ::spans() = {true, std::min(one, other), std::max(one, other)};
  const String board = ROLL::board();
  const Vector<Pip> &drawn = plates();
  for (Whole row = 0; row < drawn.size(); ++row)
    GUI::NGA::set(
      page, GUI::SAC::SEAT::named(board.c_str(), row).c_str(),
      GUI::NGA::Selected{::caught(drawn[row], ::spans())});
}

void SOUND::VIEWS::ROLL::HANDS::span(SHELL::Session &session) {
  const Whole count = chosen(document()).size();
  const ::Span &last = ::spans();
  if (!last.held) return session.print(std::format(::BANDED, count));
  session.print(std::format(::SPANNED, count, last.from, last.to));
}
