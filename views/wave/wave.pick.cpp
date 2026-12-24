// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../timeline.hpp"
#include "../../transport.hpp"
#include "wave.internal.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

struct Pick {
  VIEWS::LANE::Mark mark;
  Whole scope = NONE, row = NONE;
};
VIEWS::Sided<Pick> picked;

auto opening(Whole scope) -> Whole {
  const Vector<WAVE::Clip> seated = WAVE::placed();
  if (scope < seated.size()) return scope;
  const Whole row = WAVE::under(seated, Float(TRANSPORT::marker().position));
  return row != NONE || seated.empty() ? row : 0;
}

}  // namespace

auto SOUND::VIEWS::WAVE::under(const Vector<Clip> &seated, Float at) -> Whole {
  for (Whole row = 0; row < seated.size(); ++row)
    if (
      at >= Float(seated[row].at) &&
      at < Float(seated[row].at + seated[row].frames))
      return row;
  return NONE;
}

auto SOUND::VIEWS::WAVE::chosen() -> Whole {
  const LANE::Mark mark = laned();
  const Whole scope = LANE::scoped(mark);
  Pick &pick = ::picked();
  if (pick.mark != mark || pick.scope != scope) pick = {mark, scope, NONE};
  if (pick.row >= placed().size()) pick.row = ::opening(scope);
  return pick.row;
}

void SOUND::VIEWS::WAVE::choose(const GUI::SAC::STROKE::Gesture &gesture) {
  if (!gesture.opened) return;
  const Whole row = under(placed(), gesture.from.at.x);
  if (row != NONE) ::picked() = {laned(), LANE::scoped(laned()), row};
}
