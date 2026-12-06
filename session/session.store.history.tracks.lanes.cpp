// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.store.history.tracks.lanes.hpp"
#include "session.store.internal.hpp"
#include "session.store.span.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot KINDED = "tl";
constexpr STRING::Hot MAPPED = "tm";
constexpr STRING::Hot LEAD = "t";

auto kinded(std::istringstream &line, Edit &edit) -> Flag {
  ARRANGEMENT::TRACK::Lane row;
  line >> row.kind;
  row.name = SESSION::rest(line);
  row.channel = ARRANGEMENT::TRACK::LANE::UNSTATED;
  if (!edit.lanes.empty()) {
    edit.lanes.back().row.kind = row.kind;
    edit.lanes.back().row.name = row.name;
    edit.lanes.back().row.channel = row.channel;
  } else if (!edit.rows.empty()) {
    edit.rows.back().row.lanes.push_back(row);
  }
  return true;
}

auto channelled(std::istringstream &line, Edit &edit) -> Flag {
  ARRANGEMENT::TRACK::Lane *row = SESSION::standing(edit);
  if (row != nullptr) SESSION::channel(line, *row);
  return true;
}

auto forced(std::istringstream &line, Edit &edit) -> Flag {
  ARRANGEMENT::TRACK::Lane *row = SESSION::standing(edit);
  if (row != nullptr) SESSION::force(line, *row);
  return true;
}

}  // namespace

auto SOUND::SESSION::standing(Edit &edit) -> ARRANGEMENT::TRACK::Lane * {
  if (!edit.lanes.empty()) return &edit.lanes.back().row;
  if (edit.rows.empty() || edit.rows.back().row.lanes.empty()) return nullptr;
  return &edit.rows.back().row.lanes.back();
}

auto SOUND::SESSION::laned(
  const String &tag, std::istringstream &line, Edit &edit) -> Flag {
  if (tag == ::KINDED) return ::kinded(line, edit);
  if (tag == String(::LEAD) + CHANNELLED) return ::channelled(line, edit);
  if (tag == String(::LEAD) + FORCED) return ::forced(line, edit);
  if (tag != ::MAPPED) return false;
  ARRANGEMENT::TRACK::Lane *row = standing(edit);
  if (row != nullptr) row->map = rest(line);
  return true;
}
