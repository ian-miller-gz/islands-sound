// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>

#include <island/gui/nga.hpp>

#include "piano.internal.hpp"
#include "piano.notation.hpp"
#include "piano.park.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace DENSITY = SOUND::VIEWS::ROLL::DENSITY;

constexpr Float GRID = DENSITY::LEAST;
constexpr Float SAME = 1.0f;
constexpr Float UNREAD = 0.0f;
constexpr STRING::Hot LINE = "density {:g}";
constexpr STRING::Hot REFUSED = "density [<factor>]";

auto clamped(Float density) -> Float {
  return std::clamp(density, DENSITY::LEAST, DENSITY::MOST);
}

auto factor(const String &token) -> Float {
  Float value = ::UNREAD;
  const char *end = token.data() + token.size();
  const std::from_chars_result read = std::from_chars(token.data(), end, value);
  return read.ec == std::errc() && read.ptr == end ? value : ::UNREAD;
}

}  // namespace

auto SOUND::VIEWS::ROLL::GET::density() -> Float {
  if (!staffed()) return ::GRID;
  const Float kept = seen().density;
  return kept == LANE::UNSET ? DENSITY::RESTING : ::clamped(kept);
}

auto SOUND::VIEWS::ROLL::spread(const GUI::NGA::Wheel &turn) -> Flag {
  if (!GET::staffed()) return false;
  const Float was = GET::density();
  faced().density = ::clamped(was * std::pow(VIEWS::WHEEL::STEP, turn.turns));
  const Float by = GET::density() / was;
  if (papered()) return true;
  bound();
  const GUI::Handle page = VIEWS::document();
  const GUI::NGA::Pan pan = GUI::NGA::GET::pan(page, board().c_str());
  GUI::NGA::set(
    page, board().c_str(),
    GUI::NGA::Pan{pan.x + turn.across * (by - ::SAME), pan.y});
  return true;
}

void SOUND::VIEWS::ROLL::density(SHELL::Session &session) {
  if (session.arguments.size() > 1) {
    const Float wanted = ::factor(session.arguments[1]);
    if (wanted <= ::UNREAD) return session.print(::REFUSED);
    faced().density = ::clamped(wanted);
  }
  session.print(std::format(::LINE, GET::density()));
}
