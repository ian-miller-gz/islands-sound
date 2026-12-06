// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <iterator>

#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr STRING::Hot SHOWN = "wave show {}";
constexpr STRING::Hot SETTLED = "wave spectrum size {} scale {} bands {}";
constexpr STRING::Hot LEGEND = "wave legend {:g} {:g} map {}";
constexpr STRING::Hot MAPS[] = {"warm", "grey"};
constexpr STRING::Hot TICKED = "wave hz {} {} ticks {}";
constexpr STRING::Hot CELLS = "wave spectrum {} {} cells {}";
constexpr STRING::Hot LIT = "wave spectrum {} steps {}";
constexpr STRING::Hot LOUDEST = "wave spectrum {} loudest {:.0f} {:.0f}";
constexpr STRING::Hot STATES[] = {"waiting", "ready"};
constexpr Float FIRST = 0.25f, THIRD = 0.75f;
static_assert(std::size(MAPS) == std::size(WAVE::PREFIXES));

auto loudest(const WAVE::Clip &clip, Float quarter) -> Float {
  const Vector<Float> most =
    WAVE::levels(clip, Whole(Float(clip.frames) * quarter));
  if (most.empty()) return WAVE::ORIGIN;
  const auto top = std::ranges::max_element(most);
  const auto end = std::find_if(
    top, most.end(), [&](Float level) -> Flag { return level != *top; });
  const Whole first = top - most.begin(), last = end - most.begin() - 1;
  return SPECTRUM::centre(
    WAVE::settings(), most.size(), Whole(Float(first + last) * WAVE::HALF));
}

auto lit(const WAVE::Laid &made, Whole from, Whole count) -> Whole {
  Vector<Flag> worn(SPECTRUM::STEPS, false);
  const Whole until = std::min(from + count, made.cells.size());
  for (Whole at = from; at < until; ++at) worn[made.cells[at].step] = true;
  return Whole(std::ranges::count(worn, true));
}

void settled(SHELL::Session &session) {
  const SPECTRUM::Settings held = WAVE::settings();
  session.print(std::format(
    ::SETTLED, held.size, SPECTRUM::SCALES[held.scale], WAVE::bands()));
  session.print(std::format(
    ::LEGEND, WAVE::ORIGIN - held.gain, WAVE::ORIGIN - held.gain - held.range,
    ::MAPS[std::min(WAVE::map(), std::size(::MAPS) - 1)]));
}

void plate(SHELL::Session &session, Whole plate, Whole from) {
  const WAVE::Laid &made = WAVE::GET::laid();
  const Vector<WAVE::Clip> seated = WAVE::placed();
  const Flag ready = plate < made.ready.size() && made.ready[plate];
  session.print(
    std::format(::CELLS, plate, ::STATES[ready], made.counts[plate]));
  session.print(
    std::format(::LIT, plate, ::lit(made, from, made.counts[plate])));
  if (!ready || plate >= seated.size()) return;
  session.print(std::format(
    ::LOUDEST, plate, ::loudest(seated[plate], ::FIRST),
    ::loudest(seated[plate], ::THIRD)));
}

}  // namespace

void SOUND::VIEWS::WAVE::spectrum(SHELL::Session &session) {
  session.print(std::format(::SHOWN, show().name));
  if (show().cells) ::settled(session);
  const Vector<Tick> &ticks = GET::ticks();
  if (!ticks.empty())
    session.print(std::format(
      ::TICKED, ticks.front().said, ticks.back().said, ticks.size()));
  const Laid &made = GET::laid();
  for (Whole plate = 0, from = 0; plate < made.counts.size();
       from += made.counts[plate], ++plate)
    ::plate(session, plate, from);
}
