// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../timeline.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr Whole LEAST = 1;

struct Read {
  Whole reads = 0, run = 0;
  Flag end = false;
};

auto spanned(const WAVE::Source &source, Whole total, Whole opens, Whole frames)
  -> Read {
  const Whole reads = std::min(WAVE::paced(source, opens), total);
  const Whole run = std::min(WAVE::paced(source, frames), total - reads);
  return {
    reads, std::max(run, ::LEAST),
    reads < PEAKS::GRAIN || total - reads - run < PEAKS::GRAIN};
}

}  // namespace

auto SOUND::VIEWS::WAVE::offset(const Clip &clip) -> Whole {
  return TIMELINE::RATIO::lasting(clip, clip.from);
}

auto SOUND::VIEWS::WAVE::peak(const Clip &clip, Whole opens, Whole frames)
  -> PEAKS::Peak {
  const Source source = WAVE::source(clip);
  const TIMELINE::Derived read = TIMELINE::derived(clip.stock, source.clip);
  if (read.take == nullptr || read.take->lanes.empty()) return {};
  const Take &take = *read.take;
  const Whole carried = take.lanes[0].size();
  if (carried == 0) return {};
  const Read part =
    ::spanned(source, paced(source, clip.frames), opens, frames);
  if (part.run >= carried) return PEAKS::peak(take, *read.level, 0, carried);
  const auto heard = part.end ? PEAKS::exact : PEAKS::peak;
  const Whole reads =
    TIMELINE::wrapped(offset(source.clip), part.reads, carried);
  const Whole head = std::min(part.run, carried - reads);
  const PEAKS::Peak one = heard(take, *read.level, reads, head);
  if (head == part.run) return one;
  const Whole rest = part.run - head;
  return PEAKS::joined(one, head, heard(take, *read.level, 0, rest), rest);
}
