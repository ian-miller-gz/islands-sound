// SPDX-License-Identifier: AGPL-3.0-or-later
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;

struct Folded {
  String track, lane;
};

Vector<Folded> folded;

VIEWS::Sided<Vector<VIEWS::ARRANGEMENT::Stand>> stood;

void fold(const String &track, const String &lane) {
  for (Whole at = 0; at < ::folded.size(); ++at)
    if (::folded[at].track == track && ::folded[at].lane == lane)
      return (void)::folded.erase(::folded.begin() + at);
  ::folded.push_back({track, lane});
}

void settle(const Vector<VIEWS::ARRANGEMENT::Stand> &stands) {
  Vector<Folded> kept;
  for (const Folded &fold : ::folded)
    for (const VIEWS::ARRANGEMENT::Stand &stand : stands)
      if (stand.root == fold.track && stand.fold == fold.lane) {
        kept.push_back(fold);
        break;
      }
  ::folded = kept;
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::shut(const String &track, const String &lane)
  -> Flag {
  for (const Folded &fold : ::folded)
    if (fold.track == track && fold.lane == lane) return true;
  return false;
}

void SOUND::VIEWS::ARRANGEMENT::doors() {
  const GUI::Handle page = document();
  for (const Stand &stand : ::stood()) {
    if (GUI::GET::clicked(page, caret(stand.id).c_str()))
      ::fold(stand.root, stand.fold);
    if (GUI::GET::clicked(page, armer(stand.id).c_str())) arm(stand);
  }
}

void SOUND::VIEWS::ARRANGEMENT::doors(const Vector<Stand> &stands) {
  ::settle(stands);
  carets(stands);
  ::stood() = stands;
  arms(stands);
  hushes(stands);
}
