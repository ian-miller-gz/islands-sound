// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.store.history.tracks.lanes.hpp"
#include "session.store.internal.hpp"
#include "session.store.span.hpp"

using namespace SOUND;

namespace {

auto opened(const String &tag, std::istringstream &line, Edit &edit) -> Flag {
  if (tag == "tt") {
    Row one;
    line >> one.track;
    one.row.name = SESSION::rest(line);
    edit.rows.push_back(one);
    return true;
  }
  if (tag != "tn") return false;
  Laning one;
  Whole admits = 0, bypassed = 0;
  line >> one.track >> one.lane >> admits >> bypassed >> one.port.kind;
  one.admits = admits != 0;
  one.port.bypassed = bypassed != 0;
  one.port.name = SESSION::rest(line);
  edit.lanes.push_back(one);
  return true;
}

auto headed(const String &tag, std::istringstream &line, Edit &edit) -> Flag {
  if (edit.rows.empty()) return true;
  ARRANGEMENT::Track &row = edit.rows.back().row;
  if (tag == "tb")
    row.bus = true;
  else if (tag == "tc")
    line >> row.colour;
  else
    row.root = SESSION::rest(line);
  return true;
}

auto hushed(const String &tag, Edit &edit) -> Flag {
  const String bare = tag.substr(1);
  ARRANGEMENT::TRACK::Lane *lane = SESSION::standing(edit);
  if (lane != nullptr && SESSION::hush(bare, *lane)) return true;
  if (!edit.rows.empty()) SESSION::hush(bare, edit.rows.back().row);
  return true;
}

auto hung(const String &tag, std::istringstream &line, Edit &edit) -> Flag {
  if (tag.starts_with("t") && SESSION::hushes(tag.substr(1)))
    return ::hushed(tag, edit);
  if (tag == "tb" || tag == "tk" || tag == "tc")
    return ::headed(tag, line, edit);
  ARRANGEMENT::TRACK::Lane *row = SESSION::standing(edit);
  if (row == nullptr) return true;
  if (SESSION::hangs(tag))
    SESSION::tune(tag, line, *row);
  else if (tag == "tp")
    row->clips.push_back(SESSION::spanned(line));
  else
    row->outtakes.push_back(SESSION::spanned(line));
  return true;
}

}  // namespace

auto SOUND::SESSION::rowed(
  const String &tag, std::istringstream &line, Edit &edit) -> Flag {
  if (::opened(tag, line, edit) || laned(tag, line, edit)) return true;
  if (
    tag != "tb" && tag != "tk" && tag != "tc" && tag != "tp" && tag != "to" &&
    !hangs(tag) && !(tag.starts_with("t") && hushes(tag.substr(1))))
    return false;
  return ::hung(tag, line, edit);
}
