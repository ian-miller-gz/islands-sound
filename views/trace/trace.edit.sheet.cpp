// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../history.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "trace.edit.hpp"

namespace {
using namespace SOUND;
namespace TRACE = SOUND::VIEWS::TRACE;
namespace EDIT = SOUND::VIEWS::TRACE::EDIT;

constexpr STRING::Hot KINDED = "trace.edit.kind";
constexpr STRING::Hot ADMIT = "trace.edit.admit";
constexpr STRING::Hot LIT = "selected";
constexpr STRING::Hot PLAIN = "place";
constexpr STRING::Hot LADEN = "trace.edit.note.laden";
constexpr STRING::Hot KINDS = "trace.edit.kind";

auto unique(const String &name) -> String {
  const EDIT::Sheet &held = EDIT::sheet();
  Vector<String> names;
  for (const ARRANGEMENT::TRACK::Lane &lane :
       TIMELINE::held().tracks[held.track].lanes)
    names.push_back(lane.name);
  return VIEWS::unique(names, name, held.lane);
}

void written(
  const EDIT::Sheet &kept, const String &name,
  const ARRANGEMENT::TRACK::Lane &lane) {
  if (!name.empty() && name != kept.called)
    COMMANDS::named(kept.track, kept.lane, ::unique(name));
  if (kept.admitting != EDIT::admits())
    COMMANDS::admitted(kept.track, kept.lane, kept.admitting);
  if (kept.channel != lane.channel)
    COMMANDS::channel(kept.track, kept.lane, EDIT::spoken(kept.channel));
  COMMANDS::forced(kept.track, kept.lane, kept.force);
}

}  // namespace

void SOUND::VIEWS::TRACE::EDIT::lowered(GUI::Handle page) {
  if (standing(page)) VIEWS::unroom();
  GUI::set(page, PANEL, GUI::Visibility{false});
  if (VIEWS::MENU::standing()) VIEWS::MENU::lower();
  if (GUI::GET::editing(page) == NAMED) GUI::edit(page, "");
  sheet() = {};
}

void SOUND::VIEWS::TRACE::EDIT::accepted(GUI::Handle page) {
  const ARRANGEMENT::TRACK::Lane *lane = held();
  if (lane == nullptr) return lowered(page);
  const ARRANGEMENT::TRACK::Lane stood = *lane;
  const Sheet &kept = sheet();
  HISTORY::begin();
  const Flag fits = kept.kind == stood.kind ||
                    COMMANDS::recast(kept.track, kept.lane, kept.kind);
  if (fits) {
    ::written(kept, GUI::GET::text(page, NAMED), stood);
    rewired();
  }
  HISTORY::end();
  if (!fits) return void(GUI::set(page, NOTE, GUI::Text{TEXT::get(::LADEN)}));
  lowered(page);
}

auto SOUND::VIEWS::TRACE::EDIT::worded(GUI::Handle page) -> Flag {
  Sheet &held = sheet();
  const Flag took = TRACE::kinded(page, ::KINDED, ::KINDS, held.kind);
  if (GUI::GET::clicked(page, ::ADMIT)) held.admitting = !held.admitting;
  GUI::set(
    page, ::ADMIT,
    GUI::Text{TEXT::get(held.admitting ? EDIT::ADMITS : EDIT::SHUT)});
  GUI::set(page, ::ADMIT, GUI::Style{held.admitting ? ::LIT : ::PLAIN});
  return forcing(page) || took;
}
