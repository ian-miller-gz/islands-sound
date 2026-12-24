// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../score.hpp"
#include "views.pull.hpp"
#include "views.split.hpp"

namespace {
using namespace SOUND;
namespace WINDOWS = SOUND::VIEWS::WINDOWS;
namespace SPLIT = SOUND::VIEWS::SPLIT;

struct Pull {
  String id;
  Whole side = NONE;
  Flag abandoned = false;
  VIEWS::PULL::Lent lent;
};

Pull pull;
Flag pressed = false;

template <typename Asked>
auto any(Asked asked) -> Flag {
  for (Whole window = 0; window < WINDOWS::COUNT; ++window) {
    const WINDOWS::Stand stand(window);
    for (const GUI::Handle page : {SPLIT::home(), SPLIT::second()})
      if (page != GUI::NONE && asked(page)) return true;
  }
  return false;
}

}  // namespace

void SOUND::VIEWS::PULL::watch() {
  const Flag held = ::any(GUI::GET::held);
  const Flag fresh = ::any(GUI::GET::pressed);
  if (fresh || (!held && !::pressed)) ::pull = {};
  ::pressed = held;
  if (!::pull.id.empty() && VIEWS::escaped()) ::pull.abandoned = true;
}

void SOUND::VIEWS::PULL::stand(const String &id) {
  if (::pressed && ::pull.id.empty()) ::pull = {id, side(), false, {}};
}

auto SOUND::VIEWS::PULL::abandoned(const String &id) -> Flag {
  return ::pull.abandoned && ::pull.side == side() && ::pull.id == id;
}

auto SOUND::VIEWS::PULL::standing(const String &id) -> Flag {
  return !id.empty() && ::pull.id == id && !::pull.abandoned;
}

auto SOUND::VIEWS::PULL::pressing() -> Flag { return ::pressed; }

void SOUND::VIEWS::PULL::lend(const String &id, const Lent &lent) {
  if (::pull.side == side() && ::pull.id == id) ::pull.lent = lent;
}

auto SOUND::VIEWS::PULL::lent(const ATTENTION::Mark &mark, Whole row)
  -> const ARRANGEMENT::TRACK::LANE::Clip * {
  const Lent &lent = ::pull.lent;
  const Flag same = lent.row == row && lent.mark.track == mark.track &&
                    lent.mark.lane == mark.lane;
  return row != NONE && same && !::pull.abandoned ? &lent.clip : nullptr;
}
