// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../control.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "lane/lane.mark.hpp"
#include "views.ask.hpp"
#include "views.automate.hpp"
#include "views.deck.suited.hpp"
#include "views.deck.tempo.hpp"

namespace {
using namespace SOUND;
using CONTROL::Arm;

constexpr STRING::Hot ARMED = "told.armed";
constexpr STRING::Hot PARTLY = "told.armed.left";
constexpr STRING::Hot BARRED = "told.armed.barred";
constexpr STRING::Hot NAMED = "{} {}";
constexpr STRING::Hot NEXT = ", ";

struct Wanted {
  Vector<Arm> arms, left;
};

auto wanted() -> Wanted {
  Wanted all;
  for (const VIEWS::LANE::Mark &one : VIEWS::LANE::selected()) {
    Vector<Arm> &side = VIEWS::LANE::records(one.kind) ? all.arms : all.left;
    side.push_back({.track = one.track, .lane = one.lane});
  }
  if (all.arms.empty() && all.left.empty())
    all.arms = VIEWS::DECK::suited(VIEWS::ATTENTION::attended());
  return all;
}

auto spoken(const Arm &arm) -> String {
  return std::format(
    ::NAMED, TIMELINE::held().tracks[arm.track].name,
    VIEWS::AUTOMATE::titled(arm.track, arm.lane));
}

auto spoken(const Vector<Arm> &arms) -> String {
  String names;
  for (const Arm &arm : arms)
    names += (names.empty() ? String() : String(::NEXT)) + ::spoken(arm);
  return names;
}

auto said(const Wanted &wanted) -> String {
  const String arms = ::spoken(wanted.arms), left = ::spoken(wanted.left);
  if (left.empty()) return TEXT::fill(::ARMED, arms);
  if (arms.empty()) return TEXT::fill(::BARRED, left);
  return TEXT::fill(::PARTLY, arms, left);
}

}  // namespace

void SOUND::VIEWS::DECK::arm() {
  const CONTROL::Reel reel = CONTROL::reel();
  const Wanted wanted = ::wanted();
  const Flag none = wanted.arms.empty();
  if (reel.taking || (reel.armed && (none || wanted.arms == CONTROL::arms())))
    return CONTROL::arm(false);
  if (none && wanted.left.empty()) return;
  if (!none) CONTROL::drive(wanted.arms);
  CONTROL::arm(!none);
  TOLD::say(::said(wanted));
}
