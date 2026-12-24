// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../session.hpp"
#include "../commands.hpp"
#include "commands.landed.hpp"
#include "commands.left.hpp"

namespace {
using namespace SOUND;
using COMMANDS::LEFT::Offer;

Vector<Offer> offers;
Flag looked = false, taken = false;

auto silent(const Vector<Vector<Float>> &lanes) -> Flag {
  return std::ranges::all_of(lanes, [](const Vector<Float> &lane) {
    return std::ranges::all_of(
      lane, [](Float sample) { return sample == 0.0f; });
  });
}

auto empty(const CONTROL::Take &take) -> Flag {
  return take.notes.empty() && take.turned.empty() && take.dialled.empty() &&
         ::silent(take.sound.heard) &&
         std::ranges::all_of(take.sound.mixed, [](const JOURNAL::Run &run) {
           return ::silent(run.lanes);
         });
}

void look() {
  for (const String &path : JOURNAL::waiting()) {
    JOURNAL::Document document;
    if (!JOURNAL::read(path, document)) continue;
    const String session = document.session;
    const CONTROL::Take take = CONTROL::TAKE::rebuilt(document);
    if (::empty(take))
      JOURNAL::drop(path);
    else
      ::offers.push_back({path, session, take.frames});
  }
}

auto pulled() -> String {
  const String path = ::offers.front().path;
  ::offers.erase(::offers.begin());
  return path;
}

}  // namespace

auto SOUND::COMMANDS::LEFT::offered() -> const Offer * {
  if (!std::exchange(::looked, true)) ::look();
  const Flag waits = ::offers.empty() || ::taken || COMMANDS::owed();
  return waits ? nullptr : &::offers.front();
}

void SOUND::COMMANDS::LEFT::answer(Flag take) {
  if (offered() == nullptr) return;
  ::taken = take;
  if (!take) JOURNAL::drop(::pulled());
}

auto SOUND::COMMANDS::LEFT::wanted() -> String {
  if (!::taken) return {};
  const String &session = ::offers.front().session;
  const Flag elsewhere =
    session != SESSION::held().name && SESSION::exists(session);
  return elsewhere ? session : String();
}

void SOUND::COMMANDS::LEFT::waive() { ::taken = false; }

void SOUND::COMMANDS::LEFT::tend() {
  if (!::taken || COMMANDS::owed() || !wanted().empty()) return;
  ::taken = false;
  const String path = ::pulled();
  JOURNAL::Document document;
  if (!JOURNAL::read(path, document)) return;
  CONTROL::Take take = CONTROL::TAKE::rebuilt(document);
  if (LANDED::laid(take)) JOURNAL::spend(path);
}
