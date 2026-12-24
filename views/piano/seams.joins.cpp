// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../text.hpp"
#include "../views.ends.hpp"
#include "piano.seams.hpp"
#include "piano.washes.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot DRESS = "seamjoin";
constexpr STRING::Hot SAID = "piano.seam.name";
constexpr STRING::Hot TIP = "piano.seam";
constexpr Float LETTER = 14.0f;
constexpr Float WIDE = 56.0f;
constexpr Float HALF = 0.5f;
constexpr Float STILL = 0.0f, WHOLE = 1.0f;

auto tall(GUI::Handle page) -> Float {
  const Float zoom =
    GUI::NGA::GET::zoom(page, VIEWS::ROLL::board().c_str()).down;
  return VIEWS::ROLL::SEAMS::MARK / (zoom > ::STILL ? zoom : ::WHOLE);
}

auto down(GUI::Handle page, Whole system) -> Float {
  const Float tall = ::tall(page);
  const VIEWS::ROLL::SYSTEMS::System &row =
    VIEWS::ROLL::SYSTEMS::GET::systems()[system];
  const Float most = VIEWS::ROLL::ROWS::deep() - tall;
  if (VIEWS::ROLL::SYSTEMS::GET::wrapped())
    return row.north + (row.deep - tall) * ::HALF;
  const Float pan = GUI::NGA::GET::pan(page, VIEWS::ROLL::board().c_str()).y;
  const Float seen =
    std::min(VIEWS::ROLL::window().h, VIEWS::ROLL::ROWS::deep());
  const Float middle = pan + (seen - tall) * ::HALF;
  return std::clamp(middle, ::STILL, std::max(::STILL, most));
}

}  // namespace

void SOUND::VIEWS::ROLL::SEAMS::buttoned(
  GUI::Handle page, const String &bed, const Vector<Seam> &seams,
  Whole &stood) {
  built(page, bed, seams.size(), stood, "button", ::DRESS);
  if (seams.empty()) return;
  GUI::set(page, bed.c_str(), GUI::Depth{ROLL::OVER});
  const Float scale = scaled() > ::STILL ? scaled() : ::WHOLE;
  const Float wide = ::WIDE / scale;
  for (Whole seam = 0; seam < seams.size(); ++seam) {
    const String id = GUI::SAC::SEAT::named(bed.c_str(), seam);
    GUI::set(page, id.c_str(), GUI::Text{TEXT::get(::SAID)});
    GUI::set(page, id.c_str(), GUI::Size{::LETTER});
    VIEWS::TOOLTIPS::note(page, id, ::TIP);
    const SYSTEMS::Place at = SYSTEMS::placed(seams[seam].at);
    const Float aside =
      seams[seam].lined ? VIEWS::ENDS::HELD / scale * ::HALF : -wide * ::HALF;
    GUI::set(
      page, id.c_str(),
      GUI::Position{
        SYSTEMS::edged(at.system, seams[seam].at) + aside,
        ::down(page, at.system)});
    GUI::set(page, id.c_str(), GUI::Extent{wide, ::tall(page)});
  }
}
