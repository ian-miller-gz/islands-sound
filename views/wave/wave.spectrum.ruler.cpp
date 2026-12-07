// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <iterator>

#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../../text.hpp"
#include "wave.overs.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr STRING::Hot PATTERN = "wavehz", INK = "muted";
constexpr STRING::Hot HERTZ = "{:g}", KILO = "wavehz.kilo";
constexpr Float TICKS[] = {50, 100, 200, 500, 1000, 2000, 5000, 10000};
constexpr Float STRIDE = 2000.0f, THOUSAND = 1000.0f;
constexpr Float INSET = 4.0f, WIDE = 32.0f, TALL = 14.0f, RAISED = 3.0f;

VIEWS::Sided<VIEWS::Pool> pool;
VIEWS::Sided<Vector<WAVE::Tick>> laid;

auto named(Whole at) -> String { return std::format("{}.{}", ::PATTERN, at); }

auto said(Float hz) -> String {
  return hz < ::THOUSAND
           ? std::format(::HERTZ, hz)
           : TEXT::fill(::KILO, std::format(::HERTZ, hz / ::THOUSAND));
}

auto offered(const SPECTRUM::Settings &settings, Whole bands) -> Vector<Float> {
  if (settings.scale != SPECTRUM::LINEAR)
    return {std::begin(::TICKS), std::end(::TICKS)};
  Vector<Float> strides;
  for (Float hz = ::STRIDE; SPECTRUM::band(settings, bands, hz) < Float(bands);
       hz += ::STRIDE)
    strides.push_back(hz);
  return strides;
}

auto ticks() -> Vector<WAVE::Tick> {
  const SPECTRUM::Settings settings = WAVE::settings();
  const Whole bands = WAVE::bands();
  const Float deep = WAVE::deep();
  Vector<WAVE::Tick> kept;
  for (const Float hz : ::offered(settings, bands)) {
    const Float row = SPECTRUM::band(settings, bands, hz);
    const Float top =
      deep * (WAVE::FULL - row / Float(bands)) - ::TALL * WAVE::HALF;
    if (
      row < WAVE::ORIGIN || top < WAVE::ORIGIN ||
      (!kept.empty() && kept.back().top - top < ::TALL))
      continue;
    kept.push_back({::said(hz), top});
  }
  return kept;
}

void build(GUI::Handle page, Whole count) {
  for (Whole at = count; at < ::pool().stood; ++at)
    BOARDS::drop(page, ::named(at));
  for (Whole at = ::pool().stood; at < count; ++at) {
    const String id = ::named(at);
    BOARDS::place(page, WAVE::board().c_str(), WAVE::LABEL, id, {}, {});
    GUI::set(page, id.c_str(), GUI::Style{::INK});
    GUI::set(page, id.c_str(), GUI::Depth{::RAISED});
    GUI::set(page, id.c_str(), GUI::Size{GUI::GET::size(page, ::PATTERN)});
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  }
  VIEWS::built(::pool(), count);
}

}  // namespace

void SOUND::VIEWS::WAVE::SHED::ticks() {
  VIEWS::reborn(::pool());
  ::build(document(), 0);
  ::laid().clear();
}

void SOUND::VIEWS::WAVE::ticks() {
  const GUI::Handle page = document();
  ::laid() = show().cells ? ::ticks() : Vector<Tick>{};
  VIEWS::reborn(::pool());
  const Whole count = ::laid().size();
  if (count > ::pool().stood) ::build(page, count);
  VIEWS::light(::pool(), ::named, count);
  for (Whole at = 0; at < count; ++at) {
    const String id = ::named(at);
    GUI::set(page, id.c_str(), GUI::Position{::INSET, ::laid()[at].top});
    GUI::set(page, id.c_str(), GUI::Extent{::WIDE, ::TALL});
    GUI::set(page, id.c_str(), GUI::Text{::laid()[at].said});
  }
}

auto SOUND::VIEWS::WAVE::GET::ticks() -> const Vector<Tick> & {
  return ::laid();
}
