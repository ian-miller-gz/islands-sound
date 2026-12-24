// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <string>

#include "../../text.hpp"
#include "developer.node.hpp"
#include "developer.sheet.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace NODE = DEVELOPER::NODE;
using PROPOSALS::Change;

constexpr STRING::Hot SHEETED = "developer.where.sheet";
constexpr STRING::Hot UNSTATED = "developer.where.unstated";
constexpr STRING::Hot COMPOSED = "developer.where.composed";

auto written(const String &key) -> String {
  GUI::Look now = NODE::look();
  if (key == NODE::STYLE) return now.style;
  if (key == NODE::TEXT) return now.properties.text;
  if (key == NODE::VISIBLE)
    return now.properties.visible ? NODE::YES : NODE::NO;
  const Float *field = NODE::field(now.properties, key);
  return field == nullptr ? String() : DEVELOPER::number(*field);
}

auto where(const Change &change) -> String {
  const DEVELOPER::SHEET::Line *line = DEVELOPER::SHEET::line(change.id);
  if (line == nullptr) return TEXT::get(::COMPOSED);
  const Flag stated = !line->value(change.key).empty();
  return TEXT::fill(stated ? ::SHEETED : ::UNSTATED, line->file, line->number);
}

auto stepped(
  const String &key, const String &from, const String &step, const String &back)
  -> String {
  Float start = 0.0f, more = 0.0f, less = 0.0f;
  if (
    std::ranges::find(NODE::NUMBERS, key) == std::end(NODE::NUMBERS) ||
    !DEVELOPER::number(from, start) || !DEVELOPER::number(step, more) ||
    !DEVELOPER::number(back, less))
    return step;
  return DEVELOPER::number(start + more - less);
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::NODE::field(
  GUI::Properties &properties, const String &key) -> Float * {
  if (key == X) return &properties.position.x;
  if (key == Y) return &properties.position.y;
  if (key == W) return &properties.extent.w;
  if (key == H) return &properties.extent.h;
  if (key == PAD) return &properties.pad;
  if (key == SIZE) return &properties.size;
  if (key == PITCH) return &properties.pitch;
  return nullptr;
}

auto SOUND::VIEWS::DEVELOPER::NODE::shown(const String &key) -> String {
  const String now = ::written(key);
  const Change *change = PROPOSALS::found(NODE::named(key));
  if (change == nullptr) return now;
  return ::stepped(key, now, change->after, change->before);
}

void SOUND::VIEWS::DEVELOPER::NODE::turn(
  const String &key, const String &value) {
  Change change = NODE::named(key);
  const Change *standing = PROPOSALS::found(change);
  const String now = ::written(key);
  change.before = standing == nullptr ? now : standing->before;
  change.after = ::stepped(key, change.before, value, now);
  change.where = ::where(change);
  PROPOSALS::propose(change);
}
