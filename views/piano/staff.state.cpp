// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../kind.hpp"

#include "piano.modes.hpp"
#include "piano.stems.hpp"
#include "piano.staff.hpp"

namespace {
using namespace SOUND;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;

constexpr STRING::Hot WAYS[] = {"up", "down"};
static_assert(SOUND::KIND::named(WAYS));

void stems(SHELL::Session &session) {
  session.print(std::format("stems {}", STAFF::GET::stems().size()));
  for (const STAFF::Stem &stem : STAFF::GET::stems())
    session.print(std::format("stem {} {}", stem.at, ::WAYS[stem.foot]));
}

}  // namespace

void SOUND::VIEWS::ROLL::STAFF::lined(SHELL::Session &session) {
  if (!ROLL::GET::staffed() || papered()) return;
  const GUI::Extent extent = spanned();
  session.print(std::format("staff top {:g} span {:g}", extent.w, extent.h));
  session.print(std::format("lines {}", GET::lines().size()));
  for (const Line &line : GET::lines())
    session.print(
      std::format("line {} note {} {}", line.place, line.note, line.name));
  ::stems(session);
}
