// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../kind.hpp"
#include "wave.internal.hpp"
#include "../views.tools.hpp"
#include "wave.rows.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr STRING::Hot TOOLS = "wave.tools";
constexpr STRING::Hot DEPTHS[] = {TOOLS, "tools.palette"};
static_assert(SOUND::KIND::named(DEPTHS));

struct Grown {
  Whole born = 0;
  Float by = 0.0f;
};

VIEWS::WINDOWS::Each<Grown> grown;

auto inside(GUI::Handle page) -> Float {
  const Float tools = GUI::GET::extent(page, ::TOOLS).h - ::grown().by;
  return tools - GUI::GET::position(page, WAVE::ROWS).y -
         GUI::GET::extent(page, WAVE::ROWS).h;
}

auto needed(GUI::Handle page, Whole rows) -> Float {
  if (rows == 0) return 0.0f;
  const Float pad = GUI::GET::pad(page, WAVE::ROWS);
  return Float(rows) * (GUI::GET::pitch(page, WAVE::ROWS) + pad) - pad;
}

}  // namespace

void SOUND::VIEWS::WAVE::fit(GUI::Handle page, Whole rows) {
  if (VIEWS::reborn(::grown().born)) ::grown() = {.born = ::grown().born};
  const Float by = std::max(::needed(page, rows) - ::inside(page), ORIGIN);
  if (by == ::grown().by) return;
  for (STRING::Hot id : ::DEPTHS) {
    const GUI::Extent box = GUI::GET::extent(page, id);
    GUI::set(page, id, GUI::Extent{box.w, box.h + by - ::grown().by});
  }
  ::grown().by = by;
}

void SOUND::VIEWS::WAVE::SHED::band() { fit(TOOLS::page(), 0); }
