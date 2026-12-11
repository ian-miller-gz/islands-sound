// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.internal.hpp"
#include "piano.paper.hpp"
#include "piano.staff.hpp"

namespace {
using namespace SOUND;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr STRING::Hot INK = "staffline";
constexpr Float ORIGIN = 0.0f;

}  // namespace

void SOUND::VIEWS::ROLL::STAFF::paged(
  GUI::Handle page, Whole count, Float reach, Float deep) {
  const Vector<SYSTEMS::System> &table = SYSTEMS::GET::systems();
  const Float west = (RAILED - margin()) / scaled();
  Vector<SYSTEMS::Piece> pieces = {{0, ::ORIGIN, reach, ::ORIGIN}};
  for (Whole system = 1; system < table.size(); ++system)
    pieces.push_back({system, west, reach, table[system].top});
  for (Whole line = 0; line < count; ++line)
    SYSTEMS::hung(page, rule(line), pieces, {::INK, deep});
}
