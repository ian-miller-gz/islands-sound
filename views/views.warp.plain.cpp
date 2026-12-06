// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.warp.hpp"

namespace {
using namespace SOUND;

constexpr Whole COARSER = 2;
constexpr Whole TIERS = 24;
constexpr STRING::Hot BEATS = "beat";
constexpr STRING::Hot BARS = "bar";

String (*law)(Whole pulse) = nullptr;

auto plain(const TRANSPORT::Section &one) -> Vector<GUI::SAC::LADDER::Rung> {
  Vector<GUI::SAC::LADDER::Rung> rungs;
  for (Whole span = one.beat;
       span > 0 && span < one.bar && one.bar % span == 0; span *= ::COARSER)
    rungs.push_back({span, ::BEATS, ::law});
  Whole span = one.bar;
  for (Whole tier = 0; span > 0 && tier < ::TIERS; ++tier, span *= ::COARSER)
    rungs.push_back({span, ::BARS, ::law});
  return rungs;
}

auto west(const VIEWS::WARP::Axis &axis) -> Whole {
  return axis.pan <= 0.0f ? 0 : TRANSPORT::pulsed(Whole(axis.pan));
}

}  // namespace

auto SOUND::VIEWS::WARP::ruled(
  String (*stated)(Whole pulse),
  const Axis &axis) -> Vector<GUI::SAC::LADDER::Mark> {
  ::law = stated;
  return dressed(::plain, axis);
}

auto SOUND::VIEWS::WARP::stepped(const Axis &axis) -> Whole {
  const Float pulse = local(axis.pan);
  const GUI::SAC::LADDER::Rung rung = GUI::SAC::LADDER::climb(
    ::plain(VIEWS::standing(TRANSPORT::sections(), ::west(axis))),
    axis.scale * pulse, axis.crowd);
  return Whole(Float(rung.span) * pulse);
}

auto SOUND::VIEWS::WARP::barred(Whole frame) -> Span {
  const Span bar = TRANSPORT::barred(TRANSPORT::pulsed(frame));
  Span framed = {TRANSPORT::framed(bar.from), TRANSPORT::framed(bar.to)};
  if (framed.from > frame && bar.from > 0) {
    const Span before = TRANSPORT::barred(bar.from - 1);
    framed = {TRANSPORT::framed(before.from), framed.from};
  }
  return framed;
}
