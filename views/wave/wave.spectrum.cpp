// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <limits>

#include "../../timeline.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

struct Read {
  SPECTRUM::Settings settings;
  const SPECTRUM::Picture &picture;
  const WAVE::Clip &clip;
  WAVE::Source source;
  Whole carried = 0;
  Flag drawn = false;
};

auto fetched(const WAVE::Clip &clip) -> Read {
  const WAVE::Source source = WAVE::source(clip);
  const Take *take = TIMELINE::derived(clip.stock, source.clip).take;
  const Whole carried =
    take == nullptr || take->lanes.empty() ? 0 : take->lanes[0].size();
  const SPECTRUM::Settings settings = WAVE::settings();
  const SPECTRUM::Picture &picture =
    SPECTRUM::GET::picture(clip.stock, source.clip, settings, WAVE::bands());
  return {settings,
          picture,
          clip,
          source,
          carried,
          picture.ready && picture.bands > 0 && picture.hop > 0 && carried > 0};
}

auto levels(const Read &read, Whole opens, Whole frames) -> Vector<Float> {
  const SPECTRUM::Picture &picture = read.picture;
  opens = WAVE::paced(read.source, opens);
  frames = WAVE::paced(read.source, frames);
  const Whole columns = picture.levels.size() / picture.bands;
  Vector<Float> most(picture.bands, std::numeric_limits<Float>::lowest());
  for (Whole along = 0; along == 0 || along < frames; along += picture.hop) {
    const Whole column =
      TIMELINE::wrapped(
        WAVE::offset(read.source.clip), opens + along, read.carried) /
      picture.hop;
    if (column >= columns) continue;
    for (Whole band = 0; band < picture.bands; ++band)
      most[band] =
        std::max(most[band], picture.levels[column * picture.bands + band]);
  }
  return most;
}

void column(
  WAVE::Laid &made, const Read &read, Float at, Float run, Float deep) {
  const Vector<Float> most =
    ::levels(read, Whole(at) - read.clip.at, Whole(run));
  const Float tall = deep / Float(most.size());
  for (Whole band = 0, end = 0; band < most.size(); band = end) {
    const Whole step = SPECTRUM::step(read.settings, most[band]);
    for (end = band + 1;
         end < most.size() && SPECTRUM::step(read.settings, most[end]) == step;
         ++end) {
    }
    if (step == NONE) continue;
    made.cells.push_back(
      {at, run, deep - Float(end) * tall, Float(end - band) * tall, step});
  }
}

void plate(
  WAVE::Laid &made, const WAVE::Clip &clip, const WAVE::Span &span,
  Float deep) {
  const Read read = ::fetched(clip);
  const Whole before = made.cells.size();
  const Float west = std::max(span.west, Float(clip.at)),
              east = std::min(span.east, Float(clip.at + clip.frames));
  for (Float at = west; read.drawn && at < east; at += span.step) {
    const Float run = std::min(span.step, east - at);
    ::column(made, read, at, run, deep);
  }
  made.counts.push_back(made.cells.size() - before);
}

}  // namespace

auto SOUND::VIEWS::WAVE::laid(
  const Vector<Clip> &seated, const Span &span, Float deep) -> Laid {
  Laid made;
  for (const Clip &clip : seated) ::plate(made, clip, span, deep);
  if (made.cells.size() <= MOST) return made;
  if (span.step < span.east - span.west)
    return laid(seated, {span.west, span.east, span.step * BASE}, deep);
  made.cells.resize(MOST);
  return made;
}

auto SOUND::VIEWS::WAVE::levels(const Clip &clip, Whole opens)
  -> Vector<Float> {
  const Read read = ::fetched(clip);
  return read.drawn ? ::levels(read, opens, 0) : Vector<Float>{};
}

auto SOUND::VIEWS::WAVE::ready(const Clip &clip) -> Flag {
  return ::fetched(clip).picture.ready;
}
