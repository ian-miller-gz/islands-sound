// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;

auto alike(const TRANSPORT::Section &one, const TRANSPORT::Section &two)
  -> Flag {
  return one.at == two.at && one.bar == two.bar && one.beat == two.beat &&
         one.numerator == two.numerator;
}

auto keyed(const Key &one, const Key &two) -> Flag {
  return one.at == two.at && one.tonic == two.tonic && one.scale == two.scale;
}

auto looped(const SOUND::Span &one, const SOUND::Span &two) -> Flag {
  return one.from == two.from && one.to == two.to && one.text == two.text;
}

auto paced(const Tempo &one, const Tempo &two) -> Flag {
  return one.at == two.at && one.tempo == two.tempo;
}

auto tagged(const Tag &one, const Tag &two) -> Flag {
  return one.at == two.at && one.text == two.text;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::roomed(const Source &one, const Source &two)
  -> Flag {
  return one.wide == two.wide && one.zone == two.zone && one.edge == two.edge &&
         one.density == two.density && one.least == two.least &&
         one.drums == two.drums;
}

auto SOUND::VIEWS::ROLL::SHEET::same(const Source &one, const Source &two)
  -> Flag {
  return one.lining == two.lining && one.looping == two.looping &&
         one.bare == two.bare && one.close == two.close &&
         one.reach == two.reach &&
         std::ranges::equal(one.metres, two.metres, ::alike) &&
         std::ranges::equal(one.keys, two.keys, ::keyed) &&
         std::ranges::equal(one.loops, two.loops, ::looped) &&
         std::ranges::equal(one.tempos, two.tempos, ::paced) &&
         std::ranges::equal(one.tags, two.tags, ::tagged);
}
