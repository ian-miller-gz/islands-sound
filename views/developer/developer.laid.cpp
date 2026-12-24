// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../text.hpp"
#include "../views.tooltips.hpp"
#include "developer.internal.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
using PROPOSALS::Change;

struct Memo {
  Whole count = 0, generation = 0;
  Map<String, String> strings;
};

Vector<Change> known;
Map<GUI::Handle, Memo> memos;
Whole count = 0;

auto wanted(const Change &change) -> String {
  const Change *found =
    DEVELOPER::standing() ? PROPOSALS::found(change) : nullptr;
  return found == nullptr ? change.before : found->after;
}

void learnt(const Change &change) {
  const auto same = [&change](const Change &held) {
    return held.matches(change);
  };
  if (std::ranges::none_of(::known, same)) ::known.push_back(change);
}

void turned(const Change &change) {
  Float value = 0.0f;
  if (DEVELOPER::number(change.after, value)) CONSTANTS::turn(change.id, value);
}

void reread(GUI::Handle page, const String &id, Memo &memo) {
  const String shown = GUI::GET::text(page, id.c_str());
  const Flag own = TEXT::GET::kind(id) != TEXT::NONE;
  if (shown.empty() && !own) return;
  for (const auto &[key, was] : memo.strings) {
    if (shown != was || (own && id != key)) continue;
    GUI::set(page, id.c_str(), GUI::Text{TEXT::get(key)});
    return;
  }
}

void reworded(GUI::Handle page, Memo &memo) {
  for (const Change &change : ::known)
    if (change.what == PROPOSALS::TEXT)
      memo.strings.try_emplace(change.id, change.before);
  if (memo.strings.empty()) return;
  for (const GUI::Entry &entry : GUI::GET::roster(page))
    ::reread(page, entry.id, memo);
  for (auto &[key, was] : memo.strings) was = TEXT::get(key);
  VIEWS::TOOLTIPS::relay(page);
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::LAID::all() {
  CONSTANTS::rest();
  ::count += 1;
  for (const Change &change : PROPOSALS::held()) {
    if (change.what == PROPOSALS::CONSTANT && standing()) ::turned(change);
    if (change.what == PROPOSALS::TEXT || change.what == PROPOSALS::STYLE)
      ::learnt(change);
  }
  for (const Change &change : ::known)
    if (change.what == PROPOSALS::TEXT)
      TEXT::reword(change.id, ::wanted(change));
}

void SOUND::VIEWS::DEVELOPER::LAID::page(GUI::Handle page) {
  if (::known.empty()) return;
  for (const Change &change : ::known)
    if (change.what == PROPOSALS::STYLE) dressed(page, change);
  Memo &memo = ::memos[page];
  const Whole generation = GUI::GET::generation(page);
  if (memo.generation != generation) memo = {.generation = generation};
  if (memo.count == ::count) return;
  memo.count = ::count;
  ::reworded(page, memo);
}
