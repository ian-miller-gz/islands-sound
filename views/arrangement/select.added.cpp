// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.hpp"
#include "choice.internal.hpp"
#include "stroke.internal.hpp"

namespace {
using namespace SOUND;

VIEWS::Sided<Vector<Whole>> held;

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::added() {
  const GUI::SAC::STROKE::Gesture gesture = stroke();
  if (gesture.opened) ::held() = chosen();
  if (!gesture.closed || gesture.dragged || !gesture.shift) return;
  Vector<Whole> rows = ::held();
  for (const Whole row : chosen()) {
    const auto stood = std::ranges::find(rows, row);
    if (stood == rows.end())
      rows.push_back(row);
    else
      rows.erase(stood);
  }
  chosen(rows);
}
