// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../kind.hpp"
#include "trace.edit.hpp"

namespace {
using namespace SOUND;
namespace EDIT = SOUND::VIEWS::TRACE::EDIT;

constexpr STRING::Hot ADMIT = "trace.edit.admit";
constexpr Float GAP = 10.0f;

struct Block {
  Vector<STRING::Hot> ids;
  auto (*shown)(Whole kind) -> Flag = nullptr;
};

auto noted(Whole) -> Flag { return true; }

auto notes(Whole kind) -> Flag { return kind == KIND::NOTES; }

const Vector<Block> BLOCKS = {
  {{"trace.edit.routed", "trace.edit.to"}, KIND::channelled},
  {{"trace.edit.forced", "trace.edit.force", "trace.edit.amount"}, ::notes},
  {{EDIT::NOTE}, ::noted}};

auto foot(GUI::Handle page, STRING::Hot id) -> Float {
  return GUI::GET::position(page, id).y + GUI::GET::extent(page, id).h;
}

auto top(GUI::Handle page, const Block &block) -> Float {
  Float least = GUI::GET::position(page, block.ids.front()).y;
  for (STRING::Hot id : block.ids)
    least = std::min(least, GUI::GET::position(page, id).y);
  return least;
}

auto foot(GUI::Handle page, const Block &block) -> Float {
  Float most = ::foot(page, block.ids.front());
  for (STRING::Hot id : block.ids) most = std::max(most, ::foot(page, id));
  return most;
}

void moved(GUI::Handle page, const Block &block, Float by) {
  for (STRING::Hot id : block.ids) {
    const GUI::Position at = GUI::GET::position(page, id);
    GUI::set(page, id, GUI::Position{at.x, at.y + by});
  }
}

void shown(GUI::Handle page, const Block &block, Flag on) {
  for (STRING::Hot id : block.ids) GUI::set(page, id, GUI::Visibility{on});
}

}  // namespace

void SOUND::VIEWS::TRACE::EDIT::laid(GUI::Handle page) {
  const Whole kind = held()->kind;
  Float at = ::foot(page, ::ADMIT) + ::GAP;
  for (const ::Block &block : ::BLOCKS) {
    const Flag on = block.shown(kind);
    ::shown(page, block, on);
    if (!on) continue;
    ::moved(page, block, at - ::top(page, block));
    at = ::foot(page, block) + ::GAP;
  }
}
