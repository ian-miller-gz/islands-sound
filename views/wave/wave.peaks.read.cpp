// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../../timeline.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

auto joined(
  const PEAKS::Peak &one, Whole first, const PEAKS::Peak &two,
  Whole second) -> PEAKS::Peak {
  const Float frames = Float(first + second);
  return {
    std::min(one.least, two.least), std::max(one.most, two.most),
    (one.power * Float(first) + two.power * Float(second)) / frames};
}

}  // namespace

auto SOUND::VIEWS::WAVE::offset(const Clip &clip) -> Whole {
  if (clip.ratio == Clip{}.ratio) return clip.from;
  return Whole(std::lround(std::max(Float(clip.from) * clip.ratio, ORIGIN)));
}

auto SOUND::VIEWS::WAVE::peak(const Clip &clip, Whole opens, Whole frames)
  -> PEAKS::Peak {
  const TIMELINE::Derived source = TIMELINE::derived(clip.stock, clip);
  if (source.take == nullptr || source.take->lanes.empty()) return {};
  const Take &take = *source.take;
  const Whole carried = take.lanes[0].size();
  if (carried == 0) return {};
  if (frames >= carried) return PEAKS::peak(take, *source.level, 0, carried);
  const Whole reads = TIMELINE::wrapped(offset(clip), opens, carried);
  const Whole head = std::min(frames, carried - reads);
  const PEAKS::Peak one = PEAKS::peak(take, *source.level, reads, head);
  if (head == frames) return one;
  const Whole rest = frames - head;
  return ::joined(one, head, PEAKS::peak(take, *source.level, 0, rest), rest);
}
