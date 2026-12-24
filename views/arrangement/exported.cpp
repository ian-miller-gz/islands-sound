// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.export.hpp"
#include "choice.internal.hpp"

namespace {
using namespace SOUND;

auto chosen() -> Vector<TIMELINE::Placed> {
  Vector<TIMELINE::Placed> clips;
  const Vector<VIEWS::ARRANGEMENT::Box> &laid = VIEWS::ARRANGEMENT::boxes();
  for (const Whole row : VIEWS::ARRANGEMENT::chosen())
    if (row < laid.size())
      clips.push_back({laid[row].track, laid[row].lane, laid[row].placement});
  return clips;
}

[[maybe_unused]] const Flag offered = (VIEWS::EXPORT::offer(::chosen), true);

}  // namespace
